package dash

import (
	"log"
	"io"
	"net/http"
)

func StartDashboard() {
	mux := http.NewServeMux()

	mux.HandleFunc("GET /", func(w http.ResponseWriter, r *http.Request) {
		w.Header().Set("Content-Type", "text/html; charset=utf-8")
		_, _ = io.WriteString(w, `<!DOCTYPE html>
<html>
<head>
  <title>ProjectWorld Server Dashboard</title>
</head>
<body>
  <h1>ProjectWorld Server</h1>
  <div class="card">
    <p>HTTP API: :8080 | TCP: :8081 | UDP: :8082</p>
    <div id="queue">Loading queue...</div>
  </div>
  <script>
    async function refresh() {
      const res = await fetch('/api/stats');
      const data = await res.json();
      document.getElementById('queue').textContent = 'Queued players: ' + data.queued;
    }
    setInterval(refresh, 1000);
    refresh();
  </script>
</body>
</html>`)
	})

	mux.HandleFunc("GET /api/stats", func(w http.ResponseWriter, r *http.Request) {
		w.Header().Set("Content-Type", "application/json")
		_, _ = io.WriteString(w, `{"queued": "temp"}`)
	})

	log.Printf("Dashboard listening on http://127.0.0.1:9000")
	if err := http.ListenAndServe("127.0.0.1:9000", mux); err != nil {
		log.Printf("Dashboard error: %v", err)
	}
}

