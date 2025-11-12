#include <stdio.h>
#include <unistd.h>
#include <netdb.h>
#include <string.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <arpa/inet.h>

int main() {
    int sd, sc;
    char request[1024];
    char fileName[256];
    struct sockaddr_in srvadr;
    FILE *f;

    // Create socket
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0) {
        perror("Socket Error");
        exit(1);
    }
    printf("Client started.\n");

    // Prepare server address
    srvadr.sin_family = AF_INET;
    srvadr.sin_port = htons(4321);
    inet_pton(AF_INET, "127.0.0.1", &srvadr.sin_addr);

    // Connect to server
    sc = connect(sd, (struct sockaddr *)&srvadr, sizeof(srvadr));
    if (sc < 0) {
        perror("Connect Error");
        exit(1);
    }
    printf("Connected to server.\n");

    // Get filename from user
    printf("Enter the name of the file to send: ");
    fgets(fileName, sizeof(fileName), stdin);
    fileName[strcspn(fileName, "\n")] = '\0';  // remove newline

    // Send filename
    send(sd, fileName, strlen(fileName), 0);

    // Open file for reading
    f = fopen(fileName, "r");
    if (!f) {
        perror("File Open Error");
        close(sd);
        exit(1);
    }

    // Send file contents
    printf("Sending file data...\n");
    while (fgets(request, sizeof(request), f) != NULL) {
        send(sd, request, strlen(request), 0);
    }

    // Send end of file marker
    send(sd, "EOF", strlen("EOF"), 0);
    printf("File sent successfully.\n");

    fclose(f);
    close(sd);

    printf("Client closed.\n");
    return 0;
}
