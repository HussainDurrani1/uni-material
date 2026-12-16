#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
CRAWLER_DIR="$(cd "$SCRIPT_DIR/.." && pwd)"
TMP_DIR="$(mktemp -d)"

cleanup() {
    if [[ -n "${HTTP_PID:-}" ]]; then kill "$HTTP_PID" 2>/dev/null || true; fi
    if [[ -n "${HTTPS_PID:-}" ]]; then kill "$HTTPS_PID" 2>/dev/null || true; fi
    rm -rf "$TMP_DIR"
}
trap cleanup EXIT

wait_for_url() {
    local url="$1"
    for _ in $(seq 1 30); do
        if curl -sk --max-time 1 "$url" >/dev/null 2>&1; then
            return 0
        fi
        sleep 0.2
    done
    echo "Timed out waiting for $url"
    return 1
}

make -C "$CRAWLER_DIR" all

echo "=== Test 1: Multi-threaded HTTP Crawl + Resume (max_pages=5 then resume) ==="
python3 "$SCRIPT_DIR/test_server.py" --port 18081 --delay 0.03 &
HTTP_PID=$!
wait_for_url "http://127.0.0.1:18081/"

"$CRAWLER_DIR/crawler" -t 4 -m 5 -c 2 -v "$TMP_DIR/visited.txt" -q "$TMP_DIR/queue.txt" "http://127.0.0.1:18081/"
V_COUNT1=$(wc -l < "$TMP_DIR/visited.txt")
Q_COUNT1=$(wc -l < "$TMP_DIR/queue.txt")
echo "After Run 1: visited=$V_COUNT1, pending=$Q_COUNT1"
test "$V_COUNT1" -eq 5
test "$Q_COUNT1" -gt 0

"$CRAWLER_DIR/crawler" -t 4 -m 0 -c 3 -v "$TMP_DIR/visited.txt" -q "$TMP_DIR/queue.txt" "http://127.0.0.1:18081/" | tee "$TMP_DIR/resume.log"
grep -q "Loading '.*visited.txt'... 5 URLs found" "$TMP_DIR/resume.log"

V_COUNT2=$(wc -l < "$TMP_DIR/visited.txt")
U_COUNT2=$(sort -u "$TMP_DIR/visited.txt" | wc -l)
Q_COUNT2=$(wc -l < "$TMP_DIR/queue.txt")
echo "After Resume: visited=$V_COUNT2 (unique=$U_COUNT2), pending=$Q_COUNT2"
test "$V_COUNT2" -eq 13
test "$U_COUNT2" -eq 13
test "$Q_COUNT2" -eq 0

echo "=== Test 2: SIGINT Interrupt + Resume ==="
rm -f "$TMP_DIR/sig_visited.txt" "$TMP_DIR/sig_queue.txt"
kill "$HTTP_PID" 2>/dev/null || true
wait "$HTTP_PID" 2>/dev/null || true

python3 "$SCRIPT_DIR/test_server.py" --port 18082 --delay 0.15 &
HTTP_PID=$!
wait_for_url "http://127.0.0.1:18082/"

"$CRAWLER_DIR/crawler" -t 3 -m 0 -c 1 -v "$TMP_DIR/sig_visited.txt" -q "$TMP_DIR/sig_queue.txt" "http://127.0.0.1:18082/" &
CRAWL_PID=$!
sleep 0.5
kill -INT "$CRAWL_PID"
wait "$CRAWL_PID"

SIG_V=$(wc -l < "$TMP_DIR/sig_visited.txt")
SIG_Q=$(wc -l < "$TMP_DIR/sig_queue.txt")
echo "After SIGINT: visited=$SIG_V, pending=$SIG_Q"
test "$SIG_V" -ge 1
test "$SIG_V" -lt 13
test "$SIG_Q" -ge 1

"$CRAWLER_DIR/crawler" -t 4 -m 0 -c 5 -v "$TMP_DIR/sig_visited.txt" -q "$TMP_DIR/sig_queue.txt" "http://127.0.0.1:18082/"
SIG_V_FINAL=$(wc -l < "$TMP_DIR/sig_visited.txt")
SIG_U_FINAL=$(sort -u "$TMP_DIR/sig_visited.txt" | wc -l)
SIG_Q_FINAL=$(wc -l < "$TMP_DIR/sig_queue.txt")
echo "After SIGINT Resume: visited=$SIG_V_FINAL (unique=$SIG_U_FINAL), pending=$SIG_Q_FINAL"
test "$SIG_V_FINAL" -eq 13
test "$SIG_U_FINAL" -eq 13
test "$SIG_Q_FINAL" -eq 0

kill "$HTTP_PID" 2>/dev/null || true
wait "$HTTP_PID" 2>/dev/null || true
unset HTTP_PID

echo "=== Test 3: HTTPS Multi-threaded Crawl ==="
openssl req -x509 -newkey rsa:2048 -keyout "$TMP_DIR/key.pem" -out "$TMP_DIR/cert.pem" \
    -days 1 -nodes -subj "/CN=127.0.0.1" >/dev/null 2>&1

python3 "$SCRIPT_DIR/test_server.py" --port 18443 --delay 0.02 --https --cert "$TMP_DIR/cert.pem" --key "$TMP_DIR/key.pem" &
HTTPS_PID=$!
wait_for_url "https://127.0.0.1:18443/"

"$CRAWLER_DIR/crawler" -k -t 4 -m 0 -c 4 -v "$TMP_DIR/https_visited.txt" -q "$TMP_DIR/https_queue.txt" "https://127.0.0.1:18443/"
HTTPS_V=$(wc -l < "$TMP_DIR/https_visited.txt")
HTTPS_U=$(sort -u "$TMP_DIR/https_visited.txt" | wc -l)
HTTPS_Q=$(wc -l < "$TMP_DIR/https_queue.txt")
echo "HTTPS Result: visited=$HTTPS_V (unique=$HTTPS_U), pending=$HTTPS_Q"
test "$HTTPS_V" -eq 13
test "$HTTPS_U" -eq 13
test "$HTTPS_Q" -eq 0

echo "ALL TESTS PASSED!"
