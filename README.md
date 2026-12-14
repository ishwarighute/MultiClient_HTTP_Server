# Multi-Client HTTP Web Server in C

## Project Description

This project implements a basic HTTP web server using
the C programming language and Windows Winsock API.

The server accepts client connections and serves static
website files from the www directory.

## Technologies Used

- C Programming Language
- Windows Winsock API
- HTTP Protocol
- HTML
- CSS
- JavaScript
- GCC Compiler
- Visual Studio Code

## Main Features

1. MIME Type Mapping
2. HTTP Request Parsing
3. Static File Serving
4. Multiple Client Connections using select()
5. Graceful Server Shutdown

## Project Structure

MultiClient_HTTP_Server/
- server.c
- Makefile
- README.md
- www/
    - index.html
    - about.html
    - style.css
    - script.js

## Compilation

Open the terminal in the project directory.

Run:

gcc -Wall -Wextra -std=c11 server.c -o server.exe -lws2_32

## Execution

Run:

.\server.exe

## Access the Website

Open your browser and visit:

http://localhost:8080

## Stop the Server

Press CTRL+C in the terminal.

## Working

1. The server initializes Winsock.
2. It creates a TCP socket.
3. It binds the socket to port 8080.
4. It listens for incoming connections.
5. It uses select() to monitor client connections.
6. It parses HTTP requests.
7. It identifies the requested file.
8. It sends the HTTP response to the client.
9. It closes the client connection.
10. It shuts down gracefully when CTRL+C is pressed.