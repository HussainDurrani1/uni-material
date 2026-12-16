#!/usr/bin/env python3
import argparse
import http.server
import socketserver
import ssl
import time

PAGES = {
    "/": [
        "/about",
        "products.html",
        "/blog/index.html",
        "/contact",
    ],
    "/about": ["/", "/team", "/careers", "/broken"],
    "/products.html": ["/product/alpha", "/product/beta", "/about"],
    "/blog/index.html": ["post1.html", "post2.html", "../about", "/"],
    "/blog/post1.html": ["post2.html", "/blog/index.html", "/faq"],
    "/blog/post2.html": ["../products.html", "/contact"],
    "/contact": ["/", "/faq"],
    "/team": ["/about", "/careers"],
    "/careers": ["/team", "/faq"],
    "/product/alpha": ["/product/beta", "/products.html"],
    "/product/beta": ["/product/alpha", "/faq"],
    "/faq": ["/", "/blog/index.html"],
}


class ReusableThreadingHTTPServer(socketserver.ThreadingMixIn, http.server.HTTPServer):
    allow_reuse_address = True
    daemon_threads = True


def make_handler(delay_sec: float):
    class GraphHandler(http.server.BaseHTTPRequestHandler):
        def do_GET(self):
            if delay_sec > 0:
                time.sleep(delay_sec)

            if self.path not in PAGES:
                self.send_response(404)
                self.send_header("Content-Type", "text/html")
                self.end_headers()
                self.wfile.write(b"<html><body><h1>404 Not Found</h1></body></html>")
                return

            links_html = "\n".join(
                f'<li><a href="{link}">{link}</a></li>' for link in PAGES[self.path]
            )
            body = (
                f"<html><head><title>{self.path}</title></head>"
                f"<body><h1>Page {self.path}</h1>"
                f"<ul>{links_html}</ul>"
                f"</body></html>"
            ).encode("utf-8")

            self.send_response(200)
            self.send_header("Content-Type", "text/html; charset=utf-8")
            self.send_header("Content-Length", str(len(body)))
            self.end_headers()
            self.wfile.write(body)

        def log_message(self, format, *args):
            return

    return GraphHandler


def main():
    parser = argparse.ArgumentParser(description="Local HTTP/HTTPS graph test server")
    parser.add_argument("--port", type=int, default=18080)
    parser.add_argument("--delay", type=float, default=0.02)
    parser.add_argument("--https", action="store_true")
    parser.add_argument("--cert", default="")
    parser.add_argument("--key", default="")
    args = parser.parse_args()

    server = ReusableThreadingHTTPServer(("127.0.0.1", args.port), make_handler(args.delay))
    if args.https:
        ctx = ssl.SSLContext(ssl.PROTOCOL_TLS_SERVER)
        ctx.load_cert_chain(certfile=args.cert, keyfile=args.key)
        server.socket = ctx.wrap_socket(server.socket, server_side=True)

    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()


if __name__ == "__main__":
    main()
