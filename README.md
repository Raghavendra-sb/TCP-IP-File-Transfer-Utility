# TCP/IP File Transfer System

A client-server application that allows clients to request files from a server over a TCP/IP network connection. The server listens for incoming client connections, receives file requests, and transmits file contents back to the client.

## Features

- **Simple Client-Server Architecture**: Easy-to-understand TCP/IP socket implementation
- **File Transfer**: Efficiently transfer files of any size and type
- **Error Handling**: Proper error messages for file not found and connection issues
- **Binary File Support**: Can transfer any file type (text, images, binaries, etc.)
- **Buffered I/O**: Uses efficient buffered reading for optimal performance
- **Cross-Platform**: Compatible with Linux/Unix systems

## System Requirements

- **Operating System**: Linux/Unix-based systems
- **Compiler**: GCC (GNU C Compiler)
- **Libraries**: Standard C library (libc)
- **Network**: TCP/IP networking support

## Project Structure

```
file-transfer-system/
├── server.c          # Server application
├── client.c          # Client application
├── README.md         # This file
└── sample_files/     # (Optional) Directory for test files
```

## How It Works

### Server Side

1. Creates a TCP socket and binds it to a specified port
2. Listens for incoming client connections
3. Accepts a connection from a client
4. Receives the filename request from the client
5. Searches for the requested file
6. Sends the file contents if found, or an error message if not found
7. Closes the connection

### Client Side

1. Creates a TCP socket
2. Resolves the server's hostname
3. Connects to the server on the specified port
4. Prompts the user for a filename
5. Sends the filename to the server
6. Receives and displays the file contents
7. Closes the connection

## Compilation

### Compile the Server

```bash
gcc -o server server.c
```

### Compile the Client

```bash
gcc -o client client.c
```

### Compile Both

```bash
gcc -o server server.c && gcc -o client client.c
```

## Usage

### Starting the Server

```bash
./server <port_number>
```

**Example:**
```bash
./server 5000
```

Output:
```
SERVER: Waiting for client on port 5000...
```

### Running the Client

In a separate terminal:

```bash
./client <hostname> <port_number>
```

**Example (local machine):**
```bash
./client localhost 5000
```

**Example (remote machine):**
```bash
./client 192.168.1.100 5000
```

### Requesting a File

When the client connects, it will prompt:
```
CLIENT: Enter filename to request: 
```

Enter the filename (with full path if needed):
```
CLIENT: Enter filename to request: /home/user/documents/example.txt
```

The client will then receive and display the file contents:
```
--- File Contents ---
[File content displayed here]
--- End of File ---
```

## Example Session

### Terminal 1 (Server)

```bash
$ ./server 5000
SERVER: Waiting for client on port 5000...
SERVER: Client connected from 127.0.0.1
SERVER: Filename requested: test.txt
SERVER: File found! Transferring contents...
SERVER: File transfer completed
```

### Terminal 2 (Client)

```bash
$ ./client localhost 5000
CLIENT: Socket created
CLIENT: Connecting to localhost:5000
CLIENT: Connected to server
CLIENT: Enter filename to request: test.txt
CLIENT: Filename sent, waiting for file contents...

--- File Contents ---
Hello, World!
This is a test file.
--- End of File ---
```

## Key Constants

The programs use the following configurable constants:

- **`BUFFER_SIZE`**: 4096 bytes - Size of the read/write buffer for file transfer
- **`MAX_FILENAME`**: 256 bytes - Maximum length of the filename path

To modify these constants, edit the `#define` statements at the top of the source files.

## Error Handling

The program handles the following error conditions:

| Error | Message | Cause |
|-------|---------|-------|
| Socket Error | `ERROR opening socket` | Failed to create socket |
| Binding Error | `ERROR on binding` | Failed to bind socket to port |
| Accept Error | `ERROR on accept` | Failed to accept client connection |
| Connection Error | `ERROR connecting to server` | Failed to connect to server |
| Read Error | `ERROR reading from socket` | Failed to read from socket |
| Write Error | `ERROR writing to socket` | Failed to write to socket |
| Host Error | `ERROR: No such host` | Hostname cannot be resolved |
| File Error | `FILE_NOT_FOUND` | Requested file does not exist |

## Security Considerations

⚠️ **Important**: This is an educational program and should not be used in production environments without significant security improvements:

- **No Authentication**: Any client can connect and request any file
- **No Authorization**: No access control or file permission checks
- **No Encryption**: Data is transmitted in plaintext
- **Path Traversal**: Clients can request any file the server process can access
- **Buffer Overflow**: While improved, additional input validation is recommended

### Security Recommendations for Production

1. Implement user authentication and authorization
2. Use TLS/SSL for encrypted communication
3. Implement access control lists (ACLs)
4. Restrict file access to a specific directory
5. Add logging and monitoring
6. Implement rate limiting
7. Use secure coding practices

## Improvements Over Original Code

- ✅ Fixed `freopen()` misuse - now uses proper `fopen()`
- ✅ Replaced deprecated functions (`bzero()`, `bcopy()`) with modern alternatives
- ✅ Improved buffer management and safety
- ✅ Better error messages and logging
- ✅ More efficient file transfer using buffered I/O
- ✅ Proper socket type definitions (`socklen_t`)
- ✅ Binary file support
- ✅ Replaced unsafe `scanf()` with `fgets()`

## Troubleshooting

### "Port already in use" Error

If you get a "bind" error, the port may already be in use:

1. Wait a few seconds and try again
2. Use a different port number
3. Find and terminate the process using the port

```bash
# On Linux/Unix
netstat -tuln | grep <port_number>
lsof -i :<port_number>
```

### "Connection refused" Error

Ensure the server is running before starting the client:

1. Start the server first
2. Verify the correct hostname/IP address
3. Ensure the client and server are on the same network
4. Check firewall settings

### "File not found" Error

Verify the filename and path:

1. Use absolute paths (e.g., `/home/user/file.txt`)
2. Ensure the file exists on the server's filesystem
3. Check file permissions - the server process must have read access

## Performance Notes

- **File Size**: The program can handle files of any size due to buffered transmission
- **Buffer Size**: Larger buffers (e.g., 8192 bytes) may improve performance for large files
- **Network**: Performance depends on network bandwidth and latency
- **Efficiency**: Uses efficient `fread()` and `fwrite()` functions rather than character-by-character I/O

## Learning Objectives

This project demonstrates:

- Socket programming fundamentals
- TCP/IP client-server architecture
- Network data transmission
- File I/O operations
- Error handling in network applications
- Buffer management
- System programming concepts

#
