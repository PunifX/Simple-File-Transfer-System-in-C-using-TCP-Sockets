#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>   // For sockaddr_in, inet functions
#include <sys/socket.h>  // For socket functions
#include <netinet/in.h>  // For sockaddr_in

int main() {
    // Buffers for the filename and for reading file contents.
    // These are fixed-size for simplicity; real code should handle arbitrary lengths.
    char filename[1024];
    char message[1024];
    FILE *f;


    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0) {
        perror("Failed to create socket");
        return 1;
    }
    printf("Client socket created successfully\n");
    printf("Trying to connect...\n");

    // Configure the server address we will connect to.
  
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080); // Server port
    
    
    server_address.sin_addr.s_addr = htonl(INADDR_ANY); // placeholder for server IP

    // Connect to the server. On success connect() returns 0.
    int connection = connect(client_socket, (struct sockaddr *)&server_address, sizeof(server_address));
    if (connection < 0) {
        perror("Connect failed (invalid IP or port)");
        close(client_socket);
        return 1;
    }
    printf("Connected!\n");

    // Ask the user for the path of the file to send.
    printf("please provide the file that you are trying to send: ");
    if (!fgets(filename, sizeof(filename), stdin)) {
        fprintf(stderr, "Failed to read filename\n");
        close(client_socket);
        return 1;
    }
    filename[strcspn(filename, "\n")] = '\0'; // remove newline

    // Open the file for reading. This example treats the file as text.
    // For binary files use "rb" and send with the exact byte count from fread.
    f = fopen(filename, "r");
    if (f == NULL) {
        perror("File not found");
        close(client_socket);
        return 1;
    }

    // Send the filename first so the server knows the target name.
    // We send strlen(filename) bytes; no null terminator is sent here.
    send(client_socket, filename, strlen(filename), 0);

    // Read the file line-by-line and send each chunk.
    // This uses text-based fgets and send with strlen, which is fine for text.
    // For binary-safe transfers use fread and send the returned size.
    while (fgets(message, sizeof(message), f) != NULL) {
        send(client_socket, message, strlen(message), 0);
    }

    // Send an explicit "EOF" marker to indicate end of transfer.
    // This simple protocol assumes "EOF" will not appear as a standalone chunk
    // inside the file. A more robust protocol would use length prefixes.
    send(client_socket, "EOF", strlen("EOF"), 0);
    printf("File sent successfully.\n");

    // Clean up resources.
    fclose(f);
    close(client_socket);
    return 0;
}