# web-Cerver

A minimal HTTP/1.1 web server written from scratch in C, using only the POSIX
socket API — no external HTTP libraries. Built as a hands-on systems programming
project to understand how a web server actually works under the hood: from raw
bytes on a TCP socket, through request parsing, to serving files back to the client.

## About

This project implements the core request-response cycle of an HTTP server by hand.
It accepts TCP connections, reads the raw byte stream, parses the HTTP request
(request line + headers), maps the requested path to a file on disk, and returns
a valid HTTP/1.1 response with the file contents.

**Platform:** Linux only. The server relies on POSIX sockets(socket descriptors), so it doesn't build natively on Windows,
which uses the Winsock API instead. 

## Features

- TCP connection handling using the POSIX socket API
- Correct stream reading with accumulation until the end of the header section, handling partial reads
- HTTP request-line parsing (method, request target, HTTP version)
- HTTP header parsing into a singly linked list, with OWS handling and rejection of whitespace before the colon (per RFC 9112)
- Static file serving from a document root, mapping request paths to files on disk
- HTTP response generation (status line, `Content-Type`, `Content-Length`, body)
- `404 Not Found` for missing files and `403 Forbidden` for path traversal attempts
- Path traversal protection (rejects requests containing `..`)
- No global state — per-connection data lives in local scope

## Project structure

| File          | Responsibility                                              |
|---------------|-------------------------------------------------------------|
| `server.c`    | Socket setup, main accept loop, connection handling, reading the request stream |
| `request.c` / `request.h` | Request-line and header parsing, the linked-list header store |
| `response.c` / `response.h` | Request handlers (GET / POST) and response generation |
| `static/`     | Document root — HTML files served to clients                |

Shared data structures (`RequestLine`, `Headers`, `Method`) live in a common header.

## Build

```
gcc -g -Wall -Wextra server.c request.c response.c -o server
```

## Run

```
./server
```

The server listens on port `42069` and serves files from the `static/` directory.

## Test

Serve a file:

```
curl -v http://localhost:42069/about.html
```

Request a missing file (expects `404 Not Found`):

```
curl -v http://localhost:42069/missing.html
```

Attempt a path traversal (expects `403 Forbidden`).
Note the `--path-as-is` flag, which stops curl from normalizing the `..` away
before sending, so the server actually receives it:

```
curl -v --path-as-is "http://localhost:42069/../../etc/passwd"
```

## Roadmap

Planned / possible next steps, roughly in order:

- `Content-Type` inference from file extension (currently hardcoded to `text/html`)
- Heap-allocated file buffer (currently a stack VLA — unsafe for large files)
- Concurrency: one thread per connection (`pthread`)
- POST request handling: reading the request body based on `Content-Length`
- Robustness: bounds checks on parsing, request timeouts, `SIGPIPE` handling
- Optional: `gzip` response compression, HTTP keep-alive

## References

The implementation follows the HTTP specification and standard systems-programming
sources.

**HTTP specification**
- RFC 9112 — HTTP/1.1 message syntax and parsing (request line, headers, message body)
- RFC 9110 — HTTP semantics (fields, status codes, `Content-Type`, `Content-Length`)
- RFC 3986 — URI syntax (path and query components)
- RFC 5234 — ABNF, the grammar notation used throughout the RFCs

**Systems and network programming**
- Beej's Guide to Network Programming — socket API, `send`/`recv`, message framing
- Computer Systems: A Programmer's Perspective (CS:APP) — system-level I/O (`open`, `read`, `stat`), processes, and concurrency

## License

This is a personal learning project.
