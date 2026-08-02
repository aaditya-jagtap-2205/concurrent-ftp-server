<h1 align="center">
    <img src="./assets/logo.png" alt="Concurrent FTP Server Logo">
</h1>

<p align="center">
  <i>A concurrent, multi-client TCP file transfer server and client built from scratch in C using low-level socket programming.</i>
</p>

<h4 align="center">
  <img src="https://img.shields.io/badge/language-C-00599C?style=flat-square&logo=c&logoColor=white" />
  <img src="https://img.shields.io/badge/platform-Linux-FCC624?style=flat-square&logo=linux&logoColor=black" />
  <img src="https://img.shields.io/badge/protocol-TCP%2FIP-blue?style=flat-square" />
  <img src="https://img.shields.io/badge/topic-Network%20Programming-darkred?style=flat-square" />
  <img src="https://img.shields.io/badge/interface-CLI-black?style=flat-square" />
  <img src="https://img.shields.io/github/last-commit/aaditya-jagtap-2205/concurrent-ftp-server?style=flat-square" />
  <img src="https://img.shields.io/github/repo-size/aaditya-jagtap-2205/concurrent-ftp-server?style=flat-square" />
  <img src="https://img.shields.io/github/languages/top/aaditya-jagtap-2205/concurrent-ftp-server?style=flat-square" />
</h4>

---

# Introduction

Concurrent FTP Server is a systems/network programming project that implements a minimal FTP-style file transfer system in pure C, using raw TCP sockets and process-based concurrency instead of any external networking library.

The project demonstrates practical understanding of:

- TCP/IP socket programming
- Client-server architecture
- Process-based concurrency (`fork()`)
- Low-level file I/O over a network connection
- Custom application-level protocol design
- Error handling for network and file operations

Both the server and client are implemented and tested in a Linux development environment using GCC and standard POSIX socket APIs.

---

# How It Works

1. The **server** binds to a port and listens for incoming TCP connections.
2. On every new connection, the server **forks a child process** to handle that client independently, so multiple clients can be served concurrently without blocking each other.
3. The **client** sends the requested filename to the server.
4. The server responds with a small header — `OK <file_size>` if the file exists, or `ERR` if it doesn't.
5. On success, the server streams the file contents in `1024`-byte chunks; the client reads exactly `file_size` bytes and writes them to the output file.

```
Client                          Server
  |-------- filename ----------->|
  |<------- OK <size> -----------|   (or ERR)
  |<------- file data ...--------|
  |                               |
```

---

# Core Concepts Used

- TCP Socket Lifecycle (`socket`, `bind`, `listen`, `accept`, `connect`)
- Process-based Concurrency (`fork`)
- Custom Application Protocol (header + payload)
- Buffered File Streaming
- File Metadata via `stat()`
- Command Line Argument Parsing
- Error Handling using `perror` / `errno`

---

# System Calls Used

```c
socket()
bind()
listen()
accept()
connect()
fork()
open()
read()
write()
close()
stat()
```

---

# Project Structure

```bash
concurrent-ftp-server/
├── src/
│   ├── server.c
│   └── client.c
│
├── assets/
│   └── logo.png
│
├── Makefile
└── README.md
```

---

# Building the Project

## Clone the repository

```bash
git clone https://github.com/aaditya-jagtap-2205/concurrent-ftp-server.git
cd concurrent-ftp-server
```

---

## Compile

```bash
make
```

This builds two executables in the project root: `server` and `client`.

---

# Running the Project

## Start the server

```bash
./server <port_no>
```

Example:

```bash
./server 9090
```

## Run the client (in a separate terminal)

```bash
./client <server_ip> <port_no> <requested_filename> <save_as_filename>
```

Example:

```bash
./client 127.0.0.1 9090 testfile.txt downloaded.txt
```

Example session:

```bash
$ ./server 9090
Server waiting for client......
Client connected with IP: 127.0.0.1
New process gets created for client request
Requested filename by client: testfile.txt
File Transfer Done and CLIENT disconnected

$ ./client 127.0.0.1 9090 testfile.txt downloaded.txt
File size: 60
Download complete
```

---

# Development Environment

| Component | Details |
|---|---|
| OS | Linux |
| Compiler | GCC |
| Standard | C11 |
| Shell | Bash |

---

# Future Improvements

- Multi-threaded concurrency as an alternative to `fork()`
- Support for uploading files (client → server), not just downloading
- Directory listing command
- Resume/partial-transfer support
- Encrypted transport (TLS) instead of plain TCP
- Configurable chunk size instead of a hardcoded `1024` bytes

---

# Learning Outcomes

This project helped strengthen understanding of:

- TCP/IP socket programming fundamentals
- Client-server communication design
- Process-based concurrency and process lifecycle
- Designing a minimal application-level protocol
- Debugging network code (connection handling, partial reads/writes)

---

# License

This project is licensed under the MIT License.
