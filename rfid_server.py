from http.server import BaseHTTPRequestHandler, HTTPServer
import urllib.parse

last_card = None  # store last card so duplicates can be skipped

class RFIDHandler(BaseHTTPRequestHandler):
    def do_GET(self):
        global last_card

        print(f"Raw path: {self.path}")  # <-- debug

        parsed = urllib.parse.urlparse(self.path)
        print(f"Parsed: {parsed}")  # <-- debug

        params = urllib.parse.parse_qs(parsed.query)
        print(f"Params: {params}")  # <-- debug

        card = params.get("card", [None])[0]

        if card:
            if card == last_card:
                print(f"[SKIP] Duplicate card {card}")
                msg = f"Duplicate card {card}, skipped"
            else:
                last_card = card
                print(f"[NEW CARD] {card}")
                msg = f"Card {card} received"
        else:
            msg = "No card provided"

        # Respond back
        self.send_response(200)
        self.end_headers()
        self.wfile.write(msg.encode())

if __name__ == "__main__":
    server = HTTPServer(("0.0.0.0", 8080), RFIDHandler)
    print("Server started on port 8080...")
    server.serve_forever()
