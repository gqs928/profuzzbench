package zk

import "testing"

func FuzzDecodeReply(f *testing.F) {
	for _, seed := range [][]byte{
		make([]byte, 16),
		[]byte{0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		[]byte{0, 0, 0, 3, '/', 'a', 'b'},
	} {
		f.Add(seed)
	}
	f.Fuzz(func(t *testing.T, input []byte) {
		if len(input) > 4096 {
			input = input[:4096]
		}
		var header responseHeader
		_, _ = decodePacket(input, &header)

		var event watcherEvent
		_, _ = decodePacket(input, &event)
	})
}

func TestDecoderSmoke100(t *testing.T) {
	for i := 0; i < 100; i++ {
		input := make([]byte, i%96)
		for j := range input {
			input[j] = byte(i*31 + j*17)
		}
		var header responseHeader
		_, _ = decodePacket(input, &header)
		var event watcherEvent
		_, _ = decodePacket(input, &event)
	}
}
