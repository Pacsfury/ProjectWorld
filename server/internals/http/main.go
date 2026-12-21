package http

import (
	"io"
	"log"
	"net/http"
)

func Listen() {
	log.Printf("HTTP server listening on :8080")
	log.Fatal(http.ListenAndServe(":8080", http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		r.Body = http.MaxBytesReader(w, r.Body, 1<<10)
		defer r.Body.Close()

		body, err := io.ReadAll(r.Body)
		if err != nil {
			http.Error(w, err.Error(), http.StatusBadRequest)
			return
		}

		log.Printf("%s %s -> %s", r.Method, r.URL.Path, body)
		_, _ = io.WriteString(w, "OK\n")
	})))
}
