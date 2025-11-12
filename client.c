#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>   // For sockaddr_in, inet functions
#include <sys/socket.h>  // For socket functions
#include <netinet/in.h>  // For sockaddr_in

int main() {
    // Create TCP socket
    char filename[1024];
    char message[1024];
    FILE *f;
    int client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket <= 0) {
        printf("Failed to create socket\n");
        return 1;
    }
    printf("Client socket created successfully\n");
    printf("Trying to connect...\n");

    // Configure server address
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080);           // Server port
    server_address.sin_addr.s_addr = htonl(INADDR_ANY); // Localhost

    // Connect to server
    int connection = connect(client_socket, (struct sockaddr *)&server_address, sizeof(server_address));
    if (connection < 0) {
        printf("Invalid IP or port\n");
        return 1;
    }
    printf("Connected!\n");
    printf("please provide the file that oyu are trying to send: ");
    fgets(filename,sizeof(filename),stdin);
    filename[strcspn(filename,"\n")] = '\0';
    f=fopen(filename,"r");
    if (f == NULL) {
        perror("File not found");
        close(client_socket);
        return 1;
    }
    send(client_socket,filename,strlen(filename),0);

    while(fgets(message,sizeof(message),f) != NULL){
        send(client_socket, message, strlen(message), 0);
    }
    send(client_socket, "EOF", strlen("EOF"), 0);
    printf("File sent successfully.\n");
    fclose(f);
    
    close(client_socket);
    return 0;
}