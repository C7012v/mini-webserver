# MiniWeb Community Edition

A lightweight HTTP/1.1 web server written in C for Linux.

MiniWeb Community Edition is a simple, modular and educational web server designed to demonstrate the basic architecture of a native HTTP server using POSIX sockets, file serving, configuration files, logging and POSIX threads.

The project is intentionally kept small and dependency-free, making it suitable for learning, experimentation and further development.

## Features

* HTTP/1.1 support
* GET request handling
* Static HTML file serving
* `htdocs` document root
* Support for multiple static files
* MIME type detection
* Support for common web file types such as:

  * HTML
  * CSS
  * JavaScript
  * PNG
  * JPG/JPEG
* Configuration through `server.conf`
* Access logging
* Error logging
* Timestamped log entries
* POSIX socket-based networking
* Multithreaded client handling using `pthread`
* Multiple concurrent client connections
* Graceful server shutdown through signal handling
* Linux/POSIX compatible
* No external runtime dependencies

## Project Structure

```text
mini-webserver/
├── conf/
│   └── server.conf
│
├── htdocs/
│   └── index.html
│
├── include/
│   ├── config.h
│   ├── http.h
│   ├── logger.h
│   ├── mime.h
│   ├── server.h
│   ├── signals.h
│   └── worker.h
│
├── logs/
│   ├── access.log
│   └── error.log
│
├── src/
│   ├── config.c
│   ├── http.c
│   ├── logger.c
│   ├── main.c
│   ├── mime.c
│   ├── server.c
│   ├── signals.c
│   └── worker.c
│
├── Makefile
└── README.md
```

## Requirements

* Linux
* GCC
* GNU Make
* POSIX-compatible system
* POSIX threads (`pthread`)

On Debian/Ubuntu, the required build tools can be installed with:

```bash
sudo apt update
sudo apt install build-essential
```

## Building

Clone the repository and enter the project directory:

```bash
cd ~/mini-webserver
```

Build the server:

```bash
make
```

To remove the compiled binary:

```bash
make clean
```

## Running

Start MiniWeb with:

```bash
./miniweb
```

The default server listens on:

```text
http://localhost:8080/
```

You should see:

```text
Server listening on port 8080
```

## Testing

Open the following address in a web browser:

```text
http://localhost:8080/
```

Or test the server from a terminal:

```bash
curl -i http://localhost:8080/
```

To request the HTML file directly:

```bash
curl -i http://localhost:8080/index.html
```

## Document Root

Static web files are served from the configured document root.

The default project contains:

```text
htdocs/index.html
```

For example:

```text
http://localhost:8080/index.html
```

serves:

```text
htdocs/index.html
```

A request for:

```text
http://localhost:8080/
```

is mapped to:

```text
/index.html
```

## Configuration

Server configuration is stored in:

```text
conf/server.conf
```

The configuration supports settings such as:

* Server port
* Document root
* Access log path
* Error log path
* Worker thread count

Example configuration:

```ini
port=8080
document_root=htdocs
access_log=logs/access.log
error_log=logs/error.log
worker_threads=4
```

Make sure the configured log directory exists:

```bash
mkdir -p logs
```

## Access Logging

MiniWeb records HTTP requests in:

```text
logs/access.log
```

Example:

```text
[2026-09-04 16:27:44] client "GET /"
[2026-09-04 16:27:44] client "GET /index.html"
```

The log contains:

* Timestamp
* Client identifier
* HTTP method
* Requested path

The access log can be monitored in real time with:

```bash
tail -f logs/access.log
```

## Error Logging

Server error messages are written to:

```text
logs/error.log
```

The logger module provides separate access and error logging facilities.

## Multithreading

MiniWeb uses POSIX threads (`pthread`) to handle connected clients.

The server accepts an incoming connection and creates a worker thread for processing the client request.

The worker functionality is implemented in:

```text
src/worker.c
include/worker.h
```

This architecture allows multiple client connections to be processed concurrently.

## HTTP Processing

The HTTP handling code is implemented in:

```text
src/http.c
include/http.h
```

The current implementation supports basic HTTP GET requests for static files.

A request such as:

```http
GET /index.html HTTP/1.1
```

is parsed and the requested file is returned to the client.

## MIME Types

MIME type detection is implemented in:

```text
src/mime.c
include/mime.h
```

The server can determine the appropriate `Content-Type` for supported file extensions.

Examples:

```text
.html  -> text/html
.css   -> text/css
.js    -> application/javascript
.png   -> image/png
.jpg   -> image/jpeg
```

## Logging Module

Logging functionality is implemented in:

```text
src/logger.c
include/logger.h
```

The logger provides:

* Access logging
* Error logging
* Timestamps
* Log file management

## Signal Handling

Signal handling is implemented in:

```text
src/signals.c
include/signals.h
```

Signals are used to control server shutdown cleanly.

To stop a foreground MiniWeb process:

```text
Ctrl+C
```

## Server Module

The main socket and connection management functionality is implemented in:

```text
src/server.c
include/server.h
```

The server module is responsible for:

* Creating the listening socket
* Configuring the socket
* Binding to the configured port
* Listening for connections
* Accepting clients
* Starting worker threads
* Stopping the server

## Current Scope

MiniWeb Community Edition is currently focused on the fundamentals of a native HTTP server.

It is intended as a foundation for further development rather than a full production-grade web server.

The current implementation does not yet provide features  such as miniweb Pro edition in privacy repository:

* TLS/HTTPS
* HTTP/2
* HTTP/3
* WebSocket
* HTTP keep-alive
* Advanced request parsing
* Virtual hosts
* Authentication
* Reverse proxying
* Load balancing
* Compression
* Production-grade security hardening

These features may be considered for future development.

## Development Goals



## Design Philosophy

MiniWeb follows a simple modular architecture:

```text
Configuration
      │
      ▼
   Server
      │
      ▼
  Connection
      │
      ▼
 Worker Thread
      │
      ▼
 HTTP Handler
      │
      ▼
 Static File
      │
      ▼
   Response
```

Logging and signal handling are implemented as separate modules to keep the project maintainable and easy to extend.

## License

MiniWeb Community Edition is released under the MIT License.

See the `LICENSE` file for the complete license text.

## Community Edition

MiniWeb Community Edition is intended for:

* Learning
* Experimentation
* C programming practice
* Linux/POSIX development
* HTTP server development
* Personal projects
* Further customization



## Author

Rafal

A lightweight HTTP server project written in C for Linux/POSIX systems.

