#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>  // For sockaddr_in, inet functions
#include <sys/socket.h> // For socket functions

int main() {
    
    char filename [1024];
    char message [1024];
    char filepath[1024];
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    FILE *f;
    int file_size;
    if (server_socket < 0) {
        perror("Failed to create socket");
        return 1;
    }
    printf("Server socket created successfully\n");

    // Configure server address
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address)); // Clear structure
    server_address.sin_family = AF_INET;                // IPv4
    server_address.sin_port = htons(8080);             // Port 8080
    server_address.sin_addr.s_addr = htonl(INADDR_ANY); // Listen on all interfaces

    // Bind the socket to the address and port
    int status = bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address));
    if (status < 0) {
        perror("Bind failed");
        return 1;
    }
    printf("Bind successful\n");

    // Start listening for connections (max 5 in queue)
    listen(server_socket, 5);
    printf("Listening at 0.0.0.0:8080\n");

        struct sockaddr_in client_address;
        socklen_t len = sizeof(client_address);

        int connection = accept(server_socket, (struct sockaddr *)&client_address, &len);
        if (connection < 0) {
            perror("Connection failed\n");
        }
        printf("connected!\n");
        int filename_size = recv(connection,filename,sizeof(filename)-1,0);
        if (filename_size <= 0){
            perror("Filename recv"); 
            close(connection); 
            return 1;
        }
        filename[filename_size]='\0';
        snprintf(filepath,sizeof(filepath),"%s",filename);

        f=fopen(filepath,"w");
        if (!f) { 
            perror("fopen");
            close(connection);
            return 1; 
        }
    
        while ((file_size = recv(connection,message,sizeof(message)-1 ,0)) > 0){
            if (strcmp(message, "EOF") == 0)
            {
                break;
            }
           message[file_size] = '\0';
           fputs(message, f);
        }
    close(server_socket);
    return 0;

}