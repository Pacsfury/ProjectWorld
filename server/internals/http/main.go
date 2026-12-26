package http

import (
	"encoding/json"
	"io"
	"log"
	"net/http"
)

type MatchmakingReq struct {
	Name string `json:"name"`
	Elo  string `json:"elo"`
}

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

		if r.URL.Path == "/matchmaking" && r.Method == http.MethodPost {
			var req MatchmakingReq
			if err := json.Unmarshal(body, &req); err != nil {
				http.Error(w, "invalid json", http.StatusBadRequest)
				return
			}

			log.Printf("Player queued: %s (ELO: %s)", req.Name, req.Elo)

			w.Header().Set("Content-Type", "application/json")
			_, _ = io.WriteString(w, `{"status":"queued"}`+"\n")
			return
		}


		_, _ = io.WriteString(w, "OK\n")
	})))
}

