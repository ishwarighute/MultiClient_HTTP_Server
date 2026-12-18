# Multi-Client HTTP Web Server in C

## Project Description

This project implements a multi-client HTTP web server using the C programming language and Windows Winsock API.

The server accepts multiple client connections and serves static website files from the `www` directory.

It includes basic path validation, HTTP request handling, and configurable server port support.

## Technologies Used

- C Programming Language
- Windows Winsock API
- HTTP Protocol
- HTML
- CSS
- JavaScript
- GCC Compiler (MinGW)
- Visual Studio Code
- Cppcheck

## Main Features

1. MIME Type Mapping
2. HTTP Request Parsing
3. Static File Serving
4. Multiple Client Connections using `select()`
5. GET and HEAD Request Support
6. Path Traversal Protection
7. URL-Encoded Path Rejection
8. Configurable Server Port
9. Graceful Server Shutdown
10. Automated C Code Review using Cppcheck

## Project Structure

```text
MultiClient_HTTP_Server/
│
├── server.c
├── Makefile
├── README.md
├── CODE_REVIEW_CHECKLIST.md
├── TEAM_SETUP_GUIDE.md
│
├── .githooks/
│   └── pre-push
│
├── .github/
│   └── pull_request_template.md
│
├── scripts/
│   └── high_severity_check.sh
│
└── www/
    ├── index.html
    ├── about.html
    ├── style.css
    └── script.js
```

## Requirements

- Windows operating system
- GCC compiler (MinGW)
- GNU Make (mingw32-make)
- Visual Studio Code (recommended)

## Compilation

Open the terminal in the project directory.

Run:

```powershell
mingw32-make
```

Alternatively, compile directly using GCC:

```powershell
gcc -Wall -Wextra -std=c11 server.c -o server.exe -lws2_32
```

## Execution

### Default Port

Run:

```powershell
.\server.exe
```

The server starts on port 8080.

### Custom Port

Run:

```powershell
.\server.exe 9090
```

The server starts on port 9090.

The port must be between 1 and 65535.

## Access the Website

For the default port:

```text
http://localhost:8080
```

For a custom port:

```text
http://localhost:9090
```

## Security Features

- Rejects directory traversal attempts containing `..`.
- Rejects URL-encoded paths containing `%`.
- Rejects Windows drive specifications containing `:`.
- Rejects Windows-style backslash separators.
- Returns HTTP error responses for invalid requests and unavailable files.

## Automated Code Review

The project uses Cppcheck for static source-code analysis.

Run the high-severity issue checking script using a compatible shell:

```bash
sh scripts/high_severity_check.sh
```

The pre-push Git hook runs Cppcheck before allowing a push.

## Stop the Server

Press `CTRL+C` in the terminal.

The server closes active client connections and releases Winsock resources.

## Working

1. The server initializes Winsock.
2. It creates a TCP socket.
3. It accepts the default or user-specified port.
4. It binds the socket to the selected port.
5. It listens for incoming connections.
6. It uses `select()` to monitor client connections.
7. It parses incoming HTTP requests.
8. It validates the requested file path.
9. It identifies the requested file.
10. It sends the HTTP response to the client.
11. It closes the client connection.
12. It shuts down gracefully when CTRL+C is pressed.

## Author

Multi-Client HTTP Web Server Project