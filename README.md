# Module 5: Client-Server Networking in C

## 1. Problem Statement

For this assignment, I created a client and server program using C. The purpose was to learn how a client and server communicate with each other through a network.

The client sends a filename to the server, and the server looks for that file and sends its contents back. The program also needs to handle errors, such as when a file does not exist, the filename is invalid, or the file is larger than 2,048 characters.

## 2. Describe the Solution

I used TCP sockets to allow the client and server to communicate.

The server runs on port 8080 and waits for a client to connect. Once connected, it receives the filename from the client and checks if the file exists. If the file is found and is within the size limit, the server sends the contents back.

The client connects to the server, asks the user to enter a filename, and sends that request. It then receives the response and displays it on the screen.

I also included error handling for situations like missing files, invalid filenames, and files that are too large. The server also has signal handling so it can shut down properly.

## 3. Pros and Cons of Your Solution

### Pros
- The client and server can communicate using TCP.
- The user can request different files.
- The program checks if a file exists before sending it.
- It handles files that are too large.
- Error messages help explain when something goes wrong.
- The server can shut down without just being forcefully stopped.

### Cons
- The server handles one client at a time.
- The server uses a fixed port number.
- The client currently connects to a local server.
- The program only works with text files.
- There is no password protection or encryption.

## Conclusion

Overall, this assignment helped me understand how clients and servers communicate using C. I also got experience working with sockets, sending and receiving information, and handling different errors.
