# SDL TCP Color Grid

A simple client-server project written in C++ using SDL2 and TCP sockets.

The server generates random RGB colors and sends them to the client.
The client displays a 10×10 grid where random cells continuously change colors in real time.

---

# Features

* TCP client-server communication
* Custom lightweight text protocol
* SDL2 graphical rendering
* Multithreaded networking
* Random color updates from server
* Semaphore-based thread synchronization

---

# Project Structure

```txt
project/
│
├── client/
│   ├── main.cpp
│   ├── network.cpp
│   ├── global.h
│
├── server/
│   ├── server.cpp
│
└── README.md
```

---

# Protocol

## Client Request

```txt
REQUEST v1 random_color
```

## Server Reply

Success:

```txt
REPLY 200 R G B INDEX
```

Example:

```txt
REPLY 200 255 100 50 42
```

Error:

```txt
REPLY 404
```

---

# How It Works

1. The client opens an SDL window.
2. A networking thread repeatedly connects to the server.
3. The client sends:

```txt
REQUEST v1 random_color
```

4. The server:

   * Generates a random RGB color
   * Chooses a random grid index
   * Sends the data back

5. The client updates the corresponding cell color.

---

# Technologies Used

* C++
* SDL2
* POSIX Sockets
* Threads
* Semaphores

---

# Build Instructions

## Linux

### Install SDL2

### Arch Linux

```bash
sudo pacman -S sdl2
```

### Ubuntu/Debian

```bash
sudo apt install libsdl2-dev
```

---

# Compile

## Server

```bash
g++ server.cpp -o server
```

## Client

```bash
g++ main.cpp network.cpp -o client -lSDL2 -pthread
```

---

# Run

Start the server first:

```bash
./server
```

Then run the client:

```bash
./client
```

---

# Before

Initial grid with default colors:

![alt before picture](before.png)

---

# After

Random cells continuously changing colors from server updates:

![alt after picture](after.png)

---

# Future Improvements

* Persistent TCP connection
* Multiple clients
* Binary packet protocol
* Delta compression
* Client-side interpolation
* Dedicated networking thread pool
* GUI controls
* Custom color animations

---

# Example Output

Server console:

```txt
Client connected
Sent: REPLY 200 34 210 55 17
```

Client:

```txt
REQUEST v1 random_color
```

---

# Notes

* The networking thread polls the server every 100ms.
* Semaphore locking prevents concurrent access to the shared color grid.
* The protocol currently uses plain text messages for simplicity.

---
