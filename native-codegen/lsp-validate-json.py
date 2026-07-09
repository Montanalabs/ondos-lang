#!/usr/bin/env python3
# Read framed LSP output on stdin; exit 1 if any message body is not valid JSON.
import sys, re, json
data = sys.stdin.read()
bad = 0
for chunk in re.split(r"Content-Length:\s*\d+\r?\n\r?\n", data):
    chunk = chunk.strip()
    if not chunk:
        continue
    try:
        json.loads(chunk)
    except Exception as e:
        bad += 1
        sys.stderr.write("  malformed: %s | %s\n" % (e, chunk[:100]))
sys.exit(1 if bad else 0)
