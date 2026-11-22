package benchmarkfuzz

import (
	"bytes"
	"crypto/sha256"
	"fmt"
	"os"
	"path/filepath"
	"strconv"
	"strings"
	"testing"

	"github.com/fiorix/go-diameter/v4/diam"
	"github.com/fiorix/go-diameter/v4/diam/dict"
)

const maxInputBytes = 65535

func parseMessageStream(data []byte) (int, bool) {
	if len(data) == 0 || len(data) > maxInputBytes {
		return 0, false
	}
	reader := bytes.NewReader(data)
	frames := 0
	for reader.Len() > 0 && frames < 8 {
		remaining := reader.Len()
		if _, err := diam.ReadMessage(reader, dict.Default); err != nil || reader.Len() >= remaining {
			return frames, false
		}
		frames++
	}
	return frames, reader.Len() == 0
}

func decodeReplayInput(raw []byte) ([]byte, error) {
	const corpusHeader = "go test fuzz v1\n"
	if !bytes.HasPrefix(raw, []byte(corpusHeader)) {
		return raw, nil
	}
	encoded := strings.TrimSpace(string(raw[len(corpusHeader):]))
	if !strings.HasPrefix(encoded, "[]byte(") || !strings.HasSuffix(encoded, ")") {
		return nil, fmt.Errorf("unsupported Go fuzz corpus encoding")
	}
	decoded, err := strconv.Unquote(encoded[len("[]byte(") : len(encoded)-1])
	if err != nil {
		return nil, fmt.Errorf("decode Go fuzz corpus input: %w", err)
	}
	return []byte(decoded), nil
}

func FuzzReadMessage(f *testing.F) {
	entries, err := os.ReadDir("../../seeds/corpus")
	if err != nil {
		f.Fatalf("read seed corpus: %v", err)
	}
	added := 0
	for _, entry := range entries {
		if entry.IsDir() || filepath.Ext(entry.Name()) != ".diam" {
			continue
		}
		data, err := os.ReadFile(filepath.Join("../../seeds/corpus", entry.Name()))
		if err != nil {
			f.Fatalf("read seed %s: %v", entry.Name(), err)
		}
		f.Add(data)
		added++
	}
	if added == 0 {
		f.Fatal("no .diam seeds were registered")
	}

	f.Fuzz(func(t *testing.T, data []byte) {
		_, _ = parseMessageStream(data)
	})
}

func TestReplayCorpus(t *testing.T) {
	dir := os.Getenv("DIAMETER_REPLAY_DIR")
	if dir == "" {
		dir = "../../seeds/corpus"
	}
	entries, err := os.ReadDir(dir)
	if err != nil {
		t.Fatalf("read replay corpus %s: %v", dir, err)
	}
	total, accepted, rejected := 0, 0, 0
	for _, entry := range entries {
		if entry.IsDir() || strings.HasPrefix(entry.Name(), ".") {
			continue
		}
		path := filepath.Join(dir, entry.Name())
		raw, err := os.ReadFile(path)
		if err != nil {
			t.Fatalf("read replay input %s: %v", path, err)
		}
		data, err := decodeReplayInput(raw)
		if err != nil {
			t.Fatalf("%s: %v", entry.Name(), err)
		}
		frames, complete := parseMessageStream(data)
		status := "rejected-or-unconsumed"
		if complete {
			status = "fully-consumed"
			accepted++
		} else {
			rejected++
		}
		hash := sha256.Sum256(data)
		t.Logf("%s\tbytes=%d\tframes=%d\tsha256=%x\t%s", entry.Name(), len(data), frames, hash, status)
		total++
	}
	if total == 0 {
		t.Fatalf("no replay inputs found in %s", dir)
	}
	t.Logf("replayed=%d fully_consumed=%d rejected_or_unconsumed=%d", total, accepted, rejected)
}
