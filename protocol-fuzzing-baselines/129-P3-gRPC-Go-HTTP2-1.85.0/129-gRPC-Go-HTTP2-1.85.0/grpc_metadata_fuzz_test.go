// Package transport fuzzes the gRPC-Go metadata and HTTP/2 timeout helpers.
package transport

import (
	"bytes"
	"fmt"
	"io"
	"net"
	"os"
	"strconv"
	"strings"
	"sync"
	"sync/atomic"
	"testing"
	"time"

	"golang.org/x/net/http2"
	"golang.org/x/net/http2/hpack"
)

func benchmarkParseMetadataInput(input []byte) string {
	key := "grpc-timeout"
	value := string(input)
	if separator := bytes.IndexByte(input, 0); separator >= 0 {
		key = string(input[:separator])
		value = string(input[separator+1:])
	}

	_, metadataErr := decodeMetadataHeader(key, value)
	timeout, timeoutErr := decodeTimeout(value)
	_ = timeout
	_ = decodeGrpcMessage(value)

	if key == "grpc-timeout" {
		if timeoutErr != nil {
			return "REJECT"
		}
		return "ACCEPT"
	}
	if metadataErr != nil {
		return "REJECT"
	}
	return "ACCEPT"
}

func FuzzGrpcMetadataAndTimeoutParser(f *testing.F) {
	listener, err := net.Listen("tcp", "127.0.0.1:0")
	if err != nil {
		f.Fatalf("listen: %v", err)
	}
	var connections, wireBytes, frames, parserCalls, socketErrors atomic.Uint64
	var handlers sync.WaitGroup
	stop := make(chan struct{})
	go func() {
		for {
			conn, err := listener.Accept()
			if err != nil {
				select {
				case <-stop:
					return
				default:
					socketErrors.Add(1)
					return
				}
			}
			handlers.Add(1)
			go func() {
				defer handlers.Done()
				defer conn.Close()
				serveGrpcMetadataFuzzConn(conn, &wireBytes, &frames, &parserCalls, &socketErrors)
			}()
		}
	}()
	defer func() {
		close(stop)
		_ = listener.Close()
		handlers.Wait()
	}()

	f.Fuzz(func(t *testing.T, input []byte) {
		if len(input) > 4096 {
			input = input[:4096]
		}
		if err := sendGrpcMetadataFuzzRequest(listener.Addr().String(), input, &connections, &wireBytes, &socketErrors); err != nil {
			t.Fatalf("loopback HTTP/2 exchange: %v", err)
		}
	})
}

func sendGrpcMetadataFuzzRequest(address string, input []byte, connections, wireBytes, socketErrors *atomic.Uint64) error {
	conn, err := net.DialTimeout("tcp", address, 2*time.Second)
	if err != nil {
		socketErrors.Add(1)
		return err
	}
	defer conn.Close()
	_ = conn.SetDeadline(time.Now().Add(time.Second))
	fr := http2.NewFramer(conn, conn)
	if _, err = io.WriteString(conn, http2.ClientPreface); err == nil {
		wireBytes.Add(uint64(len(http2.ClientPreface)))
		err = fr.WriteSettings()
	}
	if err == nil {
		headerBlock := &bytes.Buffer{}
		enc := hpack.NewEncoder(headerBlock)
		key, value := "x-fuzz-bin", input
		if separator := bytes.IndexByte(input, 0); separator >= 0 {
			candidate := string(input[:separator])
			if validFuzzHeaderName(candidate) {
				key = candidate
			}
			value = input[separator+1:]
		}
		fields := []hpack.HeaderField{{Name: ":method", Value: "POST"}, {Name: ":scheme", Value: "http"}, {Name: ":path", Value: "/fuzz.Service/Call"}, {Name: ":authority", Value: "localhost"}, {Name: "grpc-timeout", Value: string(value)}, {Name: key, Value: string(value)}, {Name: "te", Value: "trailers"}}
		for _, field := range fields {
			if err = enc.WriteField(field); err != nil {
				break
			}
		}
		if err == nil {
			err = fr.WriteHeaders(http2.HeadersFrameParam{StreamID: 1, BlockFragment: headerBlock.Bytes(), EndHeaders: true, EndStream: true})
		}
		if err == nil {
			wireBytes.Add(uint64(headerBlock.Len() + 18))
			for {
				frame, readErr := fr.ReadFrame()
				if readErr != nil {
					err = readErr
					break
				}
				if _, ok := frame.(*http2.RSTStreamFrame); ok {
					break
				}
			}
		}
	}
	if err != nil {
		socketErrors.Add(1)
		return err
	}
	connections.Add(1)
	return nil
}

func validFuzzHeaderName(name string) bool {
	if name == "" {
		return false
	}
	for _, ch := range name {
		if !((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '-' || ch == '_' || ch == '.') {
			return false
		}
	}
	return true
}

func serveGrpcMetadataFuzzConn(conn net.Conn, wireBytes, frames, parserCalls, socketErrors *atomic.Uint64) {
	preface := make([]byte, len(http2.ClientPreface))
	if _, err := io.ReadFull(conn, preface); err != nil || string(preface) != http2.ClientPreface {
		socketErrors.Add(1)
		return
	}
	fr := http2.NewFramer(conn, conn)
	if err := fr.WriteSettings(); err != nil {
		socketErrors.Add(1)
		return
	}
	decoder := hpack.NewDecoder(4096, func(field hpack.HeaderField) {
		if strings.HasPrefix(field.Name, ":") {
			return
		}
		_, _ = decodeMetadataHeader(field.Name, field.Value)
		_, _ = decodeTimeout(field.Value)
		_ = decodeGrpcMessage(field.Value)
		parserCalls.Add(3)
	})
	for {
		frame, err := fr.ReadFrame()
		if err != nil {
			socketErrors.Add(1)
			return
		}
		frames.Add(1)
		switch f := frame.(type) {
		case *http2.SettingsFrame:
			if !f.IsAck() {
				if err := fr.WriteSettingsAck(); err != nil {
					socketErrors.Add(1)
					return
				}
			}
		case *http2.HeadersFrame:
			_, _ = decoder.Write(f.HeaderBlockFragment())
			if f.HeadersEnded() {
				_ = decoder.Close()
				if err := fr.WriteRSTStream(1, http2.ErrCodeNo); err != nil {
					socketErrors.Add(1)
				}
				return
			}
		case *http2.ContinuationFrame:
			_, _ = decoder.Write(f.HeaderBlockFragment())
			if f.HeadersEnded() {
				_ = decoder.Close()
				if err := fr.WriteRSTStream(1, http2.ErrCodeNo); err != nil {
					socketErrors.Add(1)
				}
				return
			}
		}
	}
}

// TestGrpcMetadataDirectTCPProbe verifies the complete wire-to-parser route
// independently of Go's subprocess-based fuzz workers.
func TestGrpcMetadataDirectTCPProbe(t *testing.T) {
	listener, err := net.Listen("tcp", "127.0.0.1:0")
	if err != nil {
		t.Fatal(err)
	}
	defer listener.Close()
	var wireBytes, frames, parserCalls, socketErrors atomic.Uint64
	serverDone := make(chan struct{})
	go func() {
		defer close(serverDone)
		conn, err := listener.Accept()
		if err != nil {
			socketErrors.Add(1)
			return
		}
		defer conn.Close()
		serveGrpcMetadataFuzzConn(conn, &wireBytes, &frames, &parserCalls, &socketErrors)
	}()
	if err := sendGrpcMetadataFuzzRequest(listener.Addr().String(), []byte("1S\x00\xffpayload"), new(atomic.Uint64), &wireBytes, &socketErrors); err != nil {
		t.Fatal(err)
	}
	<-serverDone
	if got := parserCalls.Load(); got != 9 {
		t.Fatalf("target parser calls = %d, want 9", got)
	}
	if got := frames.Load(); got < 2 {
		t.Fatalf("HTTP/2 frames = %d, want at least 2", got)
	}
	if got := socketErrors.Load(); got != 0 {
		t.Fatalf("socket errors = %d, want 0", got)
	}
	fmt.Printf("DIRECT_TCP_PROBE connections=1 client_bytes=%d frames=%d parser_calls=%d socket_errors=%d\n",
		wireBytes.Load(), frames.Load(), parserCalls.Load(), socketErrors.Load())
}

// TestGrpcMetadataDirectTCPCorpusReplay exercises every native Go fuzz corpus
// file through the same loopback HTTP/2 route used by the fuzz target.
func TestGrpcMetadataDirectTCPCorpusReplay(t *testing.T) {
	corpusDir := "testdata/fuzz/FuzzGrpcMetadataAndTimeoutParser"
	entries, err := os.ReadDir(corpusDir)
	if err != nil {
		t.Fatal(err)
	}
	listener, err := net.Listen("tcp", "127.0.0.1:0")
	if err != nil {
		t.Fatal(err)
	}
	var connections, wireBytes, frames, parserCalls, socketErrors atomic.Uint64
	var handlers sync.WaitGroup
	acceptDone := make(chan struct{})
	go func() {
		defer close(acceptDone)
		for {
			conn, err := listener.Accept()
			if err != nil {
				return
			}
			handlers.Add(1)
			go func() {
				defer handlers.Done()
				defer conn.Close()
				serveGrpcMetadataFuzzConn(conn, &wireBytes, &frames, &parserCalls, &socketErrors)
			}()
		}
	}()
	for _, entry := range entries {
		if entry.IsDir() {
			continue
		}
		path := corpusDir + "/" + entry.Name()
		encoded, err := os.ReadFile(path)
		if err != nil {
			t.Fatal(err)
		}
		input, err := decodeGrpcGoFuzzCorpus(encoded)
		if err != nil {
			t.Fatalf("decode corpus %s: %v", entry.Name(), err)
		}
		if len(input) > 4096 {
			input = input[:4096]
		}
		if err := sendGrpcMetadataFuzzRequest(listener.Addr().String(), input, &connections, &wireBytes, &socketErrors); err != nil {
			t.Fatalf("replay %s: %v", entry.Name(), err)
		}
	}
	_ = listener.Close()
	<-acceptDone
	handlers.Wait()
	if got, want := connections.Load(), uint64(len(entries)); got != want {
		t.Fatalf("successful corpus exchanges = %d, want %d files", got, want)
	}
	if got := socketErrors.Load(); got != 0 {
		t.Fatalf("socket errors = %d, want 0", got)
	}
	fmt.Printf("DIRECT_TCP_CORPUS_REPLAY files=%d connections=%d client_bytes=%d frames=%d parser_calls=%d socket_errors=%d\n",
		len(entries), connections.Load(), wireBytes.Load(), frames.Load(), parserCalls.Load(), socketErrors.Load())
}

func decodeGrpcGoFuzzCorpus(data []byte) ([]byte, error) {
	text := string(data)
	const prefix = "go test fuzz v1\n[]byte("
	if !strings.HasPrefix(text, prefix) {
		return nil, fmt.Errorf("missing Go fuzz corpus header")
	}
	quoted := strings.TrimSuffix(strings.TrimPrefix(text, prefix), ")\n")
	value, err := strconv.Unquote(quoted)
	if err != nil {
		return nil, err
	}
	return []byte(value), nil
}

// TestGrpcMetadataReplay supports one-input-per-process corpus verification.
func TestGrpcMetadataReplay(t *testing.T) {
	path := os.Getenv("GRPC_REPLAY_FILE")
	if path == "" {
		return
	}
	input, err := os.ReadFile(path)
	if err != nil {
		t.Fatal(err)
	}
	fmt.Printf("%s\t%d\t%s\n", path, len(input), benchmarkParseMetadataInput(input))
}
