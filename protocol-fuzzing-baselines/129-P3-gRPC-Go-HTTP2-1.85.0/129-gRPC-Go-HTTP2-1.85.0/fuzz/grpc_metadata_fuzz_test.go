// Package transport fuzzes the gRPC-Go metadata and HTTP/2 timeout helpers.
package transport

import (
	"bytes"
	"fmt"
	"os"
	"testing"
)

func benchmarkParseMetadataInput(input []byte) string {
	key := "grpc-timeout"
	value := string(input)
	if separator := bytes.IndexByte(input, 0); separator >= 0 {
		key = string(input[:separator])
		value = string(input[separator+1:])
	}

	_, metadataErr := decodeMetadataHeader(key, value)
	if metadataErr != nil {
		return "REJECT"
	}
	switch key {
	case "grpc-timeout":
		if _, err := decodeTimeout(value); err != nil {
			return "REJECT"
		}
	case "grpc-message":
		_ = decodeGrpcMessage(value)
	}
	return "ACCEPT"
}

func FuzzGrpcMetadataAndTimeoutParser(f *testing.F) {
	f.Fuzz(func(t *testing.T, input []byte) {
		_ = benchmarkParseMetadataInput(input)
	})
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
