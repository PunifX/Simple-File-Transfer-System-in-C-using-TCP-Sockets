#include <stdio.h>
#include <unistd.h>
#include <netdb.h>
#include <string.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <arpa/inet.h>

int main() {
    int sd, sb, sl, cnx, size;
    char request[1024];
    struct sockaddr_in srvadr;
    char fileName[256];
    FILE *f;

    // Create socket
    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0) {
        perror("Socket Error");
        exit(1);
    }
    printf("Server started.\n");

    // Prepare server address
    srvadr.sin_family = AF_INET;
    srvadr.sin_port = htons(4321);
    srvadr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    sb = bind(sd, (struct sockaddr *)&srvadr, sizeof(srvadr));
    if (sb < 0) {
        perror("Bind Error");
        exit(1);
    }
    printf("Server bound.\n");

    // Listen for connections
    sl = listen(sd, 1);
    if (sl < 0) {
        perror("Listen Error");
        exit(1);
    }
    printf("Server listening on port 4321...\n");

    // Accept connection
    cnx = accept(sd, NULL, NULL);
    if (cnx < 0) {
        perror("Accept Error");
        exit(1);
    }
    printf("Client connected.\n");

    // Receive file name
    if ((size = recv(cnx, request, sizeof(request) - 1, 0)) > 0) {
        request[size] = '\0';
        printf("File name received: %s\n", request);
    }

    snprintf(fileName, sizeof(fileName), "%s_received.txt", request);

    f = fopen(fileName, "w");
    if (!f) {
        perror("File Open Error");
        close(cnx);
        close(sd);
        exit(1);
    }

    printf("Receiving file data...\n");

    // Receive file data
    while ((size = recv(cnx, request, sizeof(request) - 1, 0)) > 0) {
        request[size] = '\0';
        if (strncmp(request, "EOF", 3) == 0)
            break;
        fputs(request, f);
    }

    printf("File received successfully and saved as '%s'.\n", fileName);

    fclose(f);
    close(cnx);
    close(sd);

    printf("Server closed.\n");
    return 0;
}
