Simple File Transfer Server (C, TCP)

This project contains a compact example of a server that receives a single file from a client over a TCP connection. Its purpose is to show the basic steps required to accept a connection and write incoming data to disk.

What the server does
- Listens for a single TCP connection on port 8080 (all interfaces).
- Expects the first message from the client to be the filename.
- Writes subsequent incoming data to a file with that name.
- The transfer ends when the server receives the literal text "EOF".
- After the file is written, the server closes the connection and exits.

How it is organized
- server.c: a minimal, linear implementation that demonstrates socket creation, bind, listen, accept, and receiving data. The code is intentionally straightforward so the sequence of operations is easy to follow.

How to compile and run
- Compile: gcc -o server server.c
- Run: ./server
The program prints simple status messages to the console. Run a matching client that sends the filename followed by the file contents and finishes with an "EOF" marker.

Protocol notes and limitations
- This example uses a plain text "EOF" token to mark the end of a transfer. That choice keeps the example short but is fragile if the token appears in the file itself.
- The server is not hardened against malformed input, long filenames, path traversal, or concurrent connections. It accepts one client and then exits.
- For binary transfers, use binary-safe operations (fwrite) and consider a length-prefixed protocol or checksums to ensure correctness.

Intent
This code is intended for learning and experimentation. It demonstrates the typical sequence used by simple TCP servers and highlights areas where a production-ready implementation would need additional work (robust message framing, error handling, security, and concurrency).
