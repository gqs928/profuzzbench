package main

import (
	"flag"
	"log"
	"net"
	"sync/atomic"

	"github.com/fiorix/go-diameter/v4/diam"
	"github.com/fiorix/go-diameter/v4/diam/avp"
	"github.com/fiorix/go-diameter/v4/diam/datatype"
	"github.com/fiorix/go-diameter/v4/diam/dict"
)

var received atomic.Uint64
var answered atomic.Uint64
var rejected atomic.Uint64

func main() {
	addr := flag.String("addr", "127.0.0.1:3868", "TCP listen address")
	flag.Parse()
	h := diam.HandlerFunc(func(c diam.Conn, m *diam.Message) {
	received.Add(1)
		cmd := m.Header.CommandCode
		if m.Header.CommandFlags&diam.RequestFlag == 0 {
			rejected.Add(1)
			c.Close()
			return
		}
		if cmd != diam.CapabilitiesExchange && cmd != diam.DeviceWatchdog && cmd != diam.DisconnectPeer {
			rejected.Add(1)
			c.Close()
			return
		}
		ans := m.Answer(2001)
		ans.NewAVP(avp.OriginHost, avp.Mbit, 0, datatype.OctetString("go-diameter.target.local"))
		ans.NewAVP(avp.OriginRealm, avp.Mbit, 0, datatype.OctetString("target.local"))
		ans.NewAVP(avp.OriginStateID, avp.Mbit, 0, datatype.Unsigned32(1))
		if _, err := ans.WriteTo(c); err != nil {
			log.Printf("write_answer_error command=%d err=%v", cmd, err)
			return
		}
		answered.Add(1)
		if n := answered.Load(); n%1000 == 0 {
			log.Printf("handled command=%d received=%d answered=%d", cmd, received.Load(), n)
		}
		if cmd == diam.DisconnectPeer {
			c.Close()
		}
	})
	server := &diam.Server{Network: "tcp", Addr: *addr, Handler: h, Dict: dict.Default}
	if host, port, err := net.SplitHostPort(*addr); err == nil {
		log.Printf("target_version=go-diameter-v4.6.0 listen=%s:%s", host, port)
	}
	log.Fatal(server.ListenAndServe())
}
