# TCP echo lab in C

One Linux program runs as a client or a single-use server. It binds to loopback port 5050. TCP carries a byte stream, so the server loops over reads and handles partial writes.

Build with `gcc -std=c11 -Wall -Wextra echo.c -o echo`. Run `./echo server` in one terminal. After **Ready**, run `./echo "sensor 4 online"` in another terminal in the same folder. The client prints **sensor 4 online** and both processes exit.

The client closes its write side after sending. The server observes end of input and closes its connection, allowing the client to finish reading. Restart the server before every example. The word server is reserved for starting the listener.
