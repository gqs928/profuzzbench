package nats

import "testing"

const maxBaselinePayload = 1 << 20

func withinBaselinePayload(data []byte) bool {
	for i := 0; i < len(data); {
		if data[i] < '0' || data[i] > '9' {
			i++
			continue
		}
		var value int
		for i < len(data) && data[i] >= '0' && data[i] <= '9' {
			digit := int(data[i] - '0')
			if value > maxBaselinePayload/10 || (value == maxBaselinePayload/10 && digit > maxBaselinePayload%10) {
				return false
			}
			value = value*10 + digit
			i++
		}
	}
	return true
}

func FuzzNATSControlStream(f *testing.F) {
	for _, seed := range [][]byte{
		[]byte("INFO {\"server_id\":\"test\",\"headers\":true}\r\n"),
		[]byte("PING\r\nPONG\r\n+OK\r\n"),
		[]byte("-ERR 'authorization violation'\r\n"),
		[]byte("MSG foo 1 4\r\ndata\r\n"),
		[]byte("HMSG foo 1 4 12\r\nNATS/1.0\r\n\r\ndata\r\n"),
	} {
		f.Add(seed)
	}
	f.Fuzz(func(t *testing.T, data []byte) {
		if len(data) > 1<<20 {
			return
		}
		if !withinBaselinePayload(data) {
			return
		}
		c := &Conn{}
		c.Opts = GetDefaultOptions()
		c.current = &Server{}
		c.initc = true
		c.status = CLOSED
		c.newReaderWriter()
		c.bw.switchToPending()
		c.ps = &parseState{}
		_ = c.parse(data)
	})
}
