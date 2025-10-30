# 🧩 Modular Unix Domain Socket (UDS) Key-Value Store

This project demonstrates a **modular server–client system** using **Unix Domain Sockets (UDS)** in C, where:
- The **server** dynamically loads a **key–value store library (`libkvstore.so`)** at runtime using `dlopen()`.
- The **client** connects via UDS and sends commands (`SET`, `GET`) to the server.
- Both client and server are modularized into multiple source files for clarity and scalability.

```

## 📁 Project Structure

mini_project/
├── kvstore.c # Dynamic key-value store implementation
├── kvstore.h # Header for kvstore
│
├── server/
│ ├── server_main.c # Server entry point (dlopen + main loop)
│ ├── server_net.c # Handles sockets, accept(), read(), write()
│ ├── server_net.h # Header for server networking
│ └── server_protocol.c # Command parsing (SET / GET)
│
├── client/
│ ├── client_main.c # Client entry point (interactive prompt)
│ ├── client_net.c # Client networking utilities
│ └── client_net.h # Header for client networking
│
└── (Generated after build)
├── libkvstore.so # Dynamic library (built from kvstore.c)
├── uds_server # Compiled server executable
└── uds_client # Compiled client executable
```

## ⚙️ 1. Build Instructions (No Makefile Used)

Make sure you are inside the **`mini_project/`** directory before running commands.

### 🧱 Step 1: Build the Dynamic Library

```
gcc -fPIC -shared -o libkvstore.so kvstore.c //this wwill create libkvstore.so
```

## Step 2: Compile Server Source Files
```
gcc -c server/server_net.c -o server_net.o
gcc -c server/server_protocol.c -o server_protocol.o
gcc -c server/server_main.c -o server_main.o

```
Now link them together:
```
gcc server_main.o server_net.o server_protocol.o -ldl -o uds_server

```

## Step 3: Compile Client Source Files
```
gcc -c client/client_net.c -o client_net.o
gcc -c client/client_main.c -o client_main.o
```
Now link them:
```
gcc client_main.o client_net.o -o uds_client

```
## Step 4: start the server
````
./uds_server
````
## Step 5: start the client

```
./uds_client

```
## Step 6: to set the key value pair
```
SET key1 value1
```
## Step 7: to get the value for a key
```
GET key1 //output : value1
```

