package udp

import (
	"log"
	"net"
)

func Listen() {
	conn, err := net.ListenPacket("udp", ":8082")
	if err != nil {
		log.Fatal(err)
	}
	defer conn.Close()
	log.Printf("UDP server listening on :8082")

	buffer := make([]byte, 1024)
	for {
		n, addr, err := conn.ReadFrom(buffer)
		if n > 0 {
			log.Printf("UDP (%s) -> %s", addr, buffer[:n])
			if _, wErr := conn.WriteTo(buffer[:n], addr); wErr != nil {
				log.Print(wErr)
			}
		}
		if err != nil {
			log.Print(err)
		}
	}
}
