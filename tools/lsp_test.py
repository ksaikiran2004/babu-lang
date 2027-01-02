import json
import os
import pathlib
import subprocess
import sys
import threading
import queue


ROOT = pathlib.Path(__file__).resolve().parents[1]
SERVER = pathlib.Path(os.environ.get("BABU_LSP_SERVER", ROOT / "tools" / "babu-lsp.exe"))
INTERPRETER = pathlib.Path(os.environ.get("BABU_INTERPRETER", ROOT / "babu.exe"))


def encode(payload):
    body = json.dumps(payload, ensure_ascii=False, separators=(",", ":")).encode("utf-8")
    return b"Content-Length: " + str(len(body)).encode("ascii") + b"\r\n\r\n" + body


def read_message(stream):
    content_length = None
    while True:
        line = stream.readline()
        if not line:
            return None
        if line in (b"\r\n", b"\n"):
            break
        if line.lower().startswith(b"content-length"):
            content_length = int(line.split(b":", 1)[1].strip())
    if content_length is None:
        return None
    body = stream.read(content_length)
    return json.loads(body.decode("utf-8"))


def main():
    process = subprocess.Popen(
        [str(SERVER), "--interpreter", str(INTERPRETER)],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
    )
    messages = queue.Queue()

    def reader():
        while True:
            message = read_message(process.stdout)
            if message is None:
                return
            messages.put(message)

    threading.Thread(target=reader, daemon=True).start()

    def send(payload):
        process.stdin.write(encode(payload))
        process.stdin.flush()

    def wait_for(predicate, timeout=5):
        import time
        deadline = time.time() + timeout
        while time.time() < deadline:
            try:
                message = messages.get(timeout=0.2)
            except queue.Empty:
                continue
            if predicate(message):
                return message
        stderr = process.stderr.read1(4096).decode("utf-8", "replace")
        raise AssertionError("Timed out waiting for LSP message. stderr: " + stderr)

    send({"jsonrpc": "2.0", "id": 1, "method": "initialize", "params": {
        "rootUri": ROOT.as_uri(), "capabilities": {}
    }})
    initialize = wait_for(lambda m: m.get("id") == 1)
    assert initialize["result"]["hoverProvider"] is True
    assert initialize["result"]["definitionProvider"] is True

    valid_uri = (ROOT / "lsp-valid.babu").as_uri()
    send({"jsonrpc": "2.0", "method": "textDocument/didOpen", "params": {
        "textDocument": {"uri": valid_uri, "languageId": "babu",
                         "version": 1, "text": "ankhe count=3; chupi(count);"}
    }})
    valid_diagnostic = wait_for(lambda m: m.get("method") == "textDocument/publishDiagnostics"
                                and m["params"]["uri"] == valid_uri)
    assert valid_diagnostic["params"]["diagnostics"] == []

    send({"jsonrpc": "2.0", "id": 2, "method": "textDocument/completion", "params": {
        "textDocument": {"uri": valid_uri}, "position": {"line": 0, "character": 0}
    }})
    completion = wait_for(lambda m: m.get("id") == 2)
    labels = {item["label"] for item in completion["result"]}
    assert {"nijama", "ankhe", "stiram", "kriya", "ivvu", "chupi",
            "to_ankhe", "length"} <= labels

    hover_uri = (ROOT / "lsp-hover.babu").as_uri()
    send({"jsonrpc": "2.0", "method": "textDocument/didOpen", "params": {
        "textDocument": {"uri": hover_uri, "languageId": "babu",
                         "version": 1, "text": "chupi(\"x\");"}
    }})
    wait_for(lambda m: m.get("method") == "textDocument/publishDiagnostics"
             and m["params"]["uri"] == hover_uri)
    send({"jsonrpc": "2.0", "id": 3, "method": "textDocument/hover", "params": {
        "textDocument": {"uri": hover_uri}, "position": {"line": 0, "character": 2}
    }})
    hover = wait_for(lambda m: m.get("id") == 3)
    assert "V1 built-in output" in hover["result"]["contents"]["value"]

    send({"jsonrpc": "2.0", "id": 4, "method": "textDocument/definition", "params": {
        "textDocument": {"uri": valid_uri}, "position": {"line": 0, "character": 23}
    }})
    definition = wait_for(lambda m: m.get("id") == 4)
    assert definition["result"]["uri"] == valid_uri
    assert definition["result"]["range"]["start"]["character"] == 6

    send({"jsonrpc": "2.0", "method": "textDocument/didChange", "params": {
        "textDocument": {"uri": valid_uri, "version": 2},
        "contentChanges": [{"text": "chupi(\"missing semicolon\")"}]
    }})
    changed_diagnostic = wait_for(
        lambda m: m.get("method") == "textDocument/publishDiagnostics"
        and m["params"]["uri"] == valid_uri)
    assert changed_diagnostic["params"]["diagnostics"]
    assert changed_diagnostic["params"]["diagnostics"][0]["code"] == "BL2002", changed_diagnostic

    send({"jsonrpc": "2.0", "method": "textDocument/didChange", "params": {
        "textDocument": {"uri": valid_uri, "version": 3},
        "contentChanges": [{"text": "ankhe count=3; chupi(count);"}]
    }})
    cleared_diagnostic = wait_for(
        lambda m: m.get("method") == "textDocument/publishDiagnostics"
        and m["params"]["uri"] == valid_uri)
    assert cleared_diagnostic["params"]["diagnostics"] == []

    invalid_uri = (ROOT / "lsp-invalid.babu").as_uri()
    send({"jsonrpc": "2.0", "method": "textDocument/didOpen", "params": {
        "textDocument": {"uri": invalid_uri, "languageId": "babu",
                         "version": 1, "text": "chupi(\"missing semicolon\")"}
    }})
    diagnostic = wait_for(lambda m: m.get("method") == "textDocument/publishDiagnostics"
                          and m["params"]["uri"] == invalid_uri)
    assert diagnostic["params"]["diagnostics"]
    assert diagnostic["params"]["diagnostics"][0]["range"]["start"]["line"] == 0
    assert diagnostic["params"]["diagnostics"][0]["code"] == "BL2002"

    send({"jsonrpc": "2.0", "id": 5, "method": "shutdown", "params": None})
    wait_for(lambda m: m.get("id") == 5)
    send({"jsonrpc": "2.0", "method": "exit", "params": None})
    process.wait(timeout=5)
    assert process.returncode == 0
    print("LSP communication test passed.")


if __name__ == "__main__":
    main()
