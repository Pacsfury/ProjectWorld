package main

import (
	httpServer "world-server/internals/http"
	tcpServer "world-server/internals/tcp"
	udpServer "world-server/internals/udp"
	dashBoard "world-server/internals/dash"
)

func main() {
	go httpServer.Listen()
	go tcpServer.Listen()
	go udpServer.Listen()
	dashBoard.StartDashboard()
}
