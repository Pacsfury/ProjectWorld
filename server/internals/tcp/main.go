package tcp

import (
	"errors"
	"io"
	"log"
	"net"
)

func Listen() {
	listener, err := net.Listen("tcp", ":8081")
	if err != nil {
		log.Fatal(err)
	}
	log.Printf("TCP server listening on :8081")

	for {
		conn, err := listener.Accept()
		if err != nil {
			log.Print(err)
			continue
		}
		go echoTCP(conn)
	}
}

func echoTCP(conn net.Conn) {
	defer conn.Close()
	buffer := make([]byte, 1024)
	for {
		n, err := conn.Read(buffer)
		if n > 0 {
			log.Printf("TCP (%s) -> %s", conn.RemoteAddr(), buffer[:n])
			if _, wErr := conn.Write(buffer[:n]); wErr != nil {
				log.Print(wErr)
				return
			}
		}
		if err != nil {
			if !errors.Is(err, io.EOF) && !errors.Is(err, net.ErrClosed) {
				log.Print(err)
			}
			return
		}
	}
}
