#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>  // For sockaddr_in, inet functions
#include <sys/socket.h> // For socket functions

int main() {
    // Buffers to hold the incoming filename and file data.
    // These sizes are simple and fixed for this example; a production server
    // should handle variable lengths and avoid fixed-size buffer issues.
    char filename[1024];
    char message[1024];
    char filepath[1024];

    // Create a TCP socket (IPv4, stream-oriented).
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    FILE *f;
    int file_size;
    if (server_socket < 0) {
        perror("Failed to create socket");
        return 1;
    }
    printf("Server socket created successfully\n");

    // Configure server address structure.
    // - AF_INET: IPv4
    // - Port 8080 is chosen here; change if needed.
    // - INADDR_ANY: listen on all network interfaces.
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address)); 
    server_address.sin_family = AF_INET;               
    server_address.sin_port = htons(8080);             
    server_address.sin_addr.s_addr = htonl(INADDR_ANY); 

    // Bind the socket to the specified IP/port so the OS directs matching
    // incoming connections to this program.
    int status = bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address));
    if (status < 0) {
        perror("Bind failed");
        return 1;
    }
    printf("Bind successful\n");

    
    listen(server_socket, 5);
    printf("Listening at 0.0.0.0:8080\n");

    // Accept a single incoming connection.
    // In this simple example the server accepts one client, receives one file,
    // then exits. A real server would typically loop and handle multiple clients.
    struct sockaddr_in client_address;
    socklen_t len = sizeof(client_address);

    int connection = accept(server_socket, (struct sockaddr *)&client_address, &len);
    if (connection < 0) {
        perror("Connection failed\n");
        close(server_socket);
        return 1;
    }
    printf("connected!\n");

    // First message from the client is expected to be the filename.
    // recv returns the number of bytes received; here we ensure the buffer is terminated.
    int filename_size = recv(connection, filename, sizeof(filename) - 1, 0);
    if (filename_size <= 0) {
        perror("Filename recv");
        close(connection);
        close(server_socket);
        return 1;
    }
    filename[filename_size] = '\0';
    // For this example, we use the received name as the local filename.
    // Be careful with untrusted input in a real system (path traversal, sanitization).
    snprintf(filepath, sizeof(filepath), "%s", filename);

    // Open the output file for writing. This will overwrite an existing file with the same name.
    f = fopen(filepath, "w");
    if (!f) {
        perror("fopen");
        close(connection);
        close(server_socket);
        return 1;
    }

    // The client sends file contents in chunks. This loop writes each chunk
    // to disk until it receives a special "EOF" message indicating the end of file.
    // Note: Using a literal "EOF" marker is simple but not robust — it assumes this exact
    // token does not appear in file contents. A length-prefixed protocol is safer.
    while ((file_size = recv(connection, message, sizeof(message) - 1, 0)) > 0) {
        // Null-terminate the received buffer before using string functions.
        message[file_size] = '\0';

        // Check for the EOF marker (exactly "EOF" in the received chunk).
        if (strcmp(message, "EOF") == 0) {
            break;
        }

        // Write the chunk to the file. Using fputs here because we treat the chunk as text.
        // For binary data, use fwrite with the received byte count.
        fputs(message, f);
    }

    // Clean up open resources.
    fclose(f);
    close(connection);
    close(server_socket);
    return 0;
}