package main

import (
	httpServer "world-server/internals/http"
	tcpServer "world-server/internals/tcp"
	udpServer "world-server/internals/udp"
)

func main() {
	go httpServer.Listen()
	go tcpServer.Listen()
	udpServer.Listen()
}
