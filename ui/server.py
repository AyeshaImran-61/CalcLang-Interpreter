
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
import json
import subprocess
import tempfile

PROJECT_DIR = Path(__file__).resolve().parent.parent
UI_DIR = Path(__file__).resolve().parent
EXECUTABLE = PROJECT_DIR / "calclang.exe"

HOST = "127.0.0.1"
PORT = 8000
MAX_SOURCE_SIZE = 100_000


class CalcLangHandler(SimpleHTTPRequestHandler):

    def __init__(self, *args, **kwargs):
        super().__init__(*args, directory=str(UI_DIR), **kwargs)

    def send_json(self, data, status=200):
        body = json.dumps(data).encode("utf-8")

        self.send_response(status)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        if self.path == "/health":
            self.send_json({
                "status": "online",
                "compiler": EXECUTABLE.exists()
            })
            return

        if self.path == "/":
            self.path = "/index.html"

        super().do_GET()

    def do_POST(self):
        if self.path not in ("/run", "/tokens"):
            self.send_json({"error": "Endpoint not found."}, 404)
            return

        try:
            length = int(self.headers.get("Content-Length", "0"))

            if length <= 0 or length > MAX_SOURCE_SIZE:
                self.send_json({"error": "Invalid or oversized request."}, 400)
                return

            request = json.loads(self.rfile.read(length).decode("utf-8"))
            source = request.get("source", "")

            if not isinstance(source, str) or not source.strip():
                self.send_json({"error": "Please enter a CalcLang program."}, 400)
                return

            if not EXECUTABLE.is_file():
                self.send_json({
                    "error": "Compiler executable not found. Compile calclang.exe first."
                }, 500)
                return

            with tempfile.NamedTemporaryFile(
                mode="w",
                suffix=".cl",
                encoding="utf-8",
                newline="\n",
                delete=False
            ) as temp_file:
                temp_file.write(source)
                source_path = Path(temp_file.name)

            try:
                command = [str(EXECUTABLE)]

                if self.path == "/tokens":
                    command.append("--tokens")

                command.append(str(source_path))

                result = subprocess.run(
                    command,
                    cwd=str(PROJECT_DIR),
                    capture_output=True,
                    text=True,
                    encoding="utf-8",
                    errors="replace",
                    timeout=5,
                    shell=False
                )

                self.send_json({
                    "success": result.returncode == 0,
                    "returncode": result.returncode,
                    "stdout": result.stdout,
                    "stderr": result.stderr
                })

            finally:
                source_path.unlink(missing_ok=True)

        except subprocess.TimeoutExpired:
            self.send_json({"error": "Execution timed out."}, 408)

        except (ValueError, UnicodeDecodeError, json.JSONDecodeError):
            self.send_json({"error": "Invalid request data."}, 400)

        except Exception as error:
            self.send_json({"error": str(error)}, 500)


if __name__ == "__main__":
    print("=" * 45)
    print("          CALCLANG IDE SERVER")
    print("=" * 45)
    print(f"Compiler: {EXECUTABLE}")
    print(f"Address:  http://{HOST}:{PORT}")
    print("Press CTRL+C to stop the server.")
    print("=" * 45)

    server = ThreadingHTTPServer((HOST, PORT), CalcLangHandler)

    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nCalcLang server stopped.")
    finally:
        server.server_close()
