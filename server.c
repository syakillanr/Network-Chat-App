#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUFFER_SIZE 1024

void handleFileTransfer(int client_socket) {
    char filename [MAX_BUFFER_SIZE];
    FILE *file;
    size_t bytesRead;
    char buffer[MAX_BUFFER_SIZE];

    recv(client_socket, filename, sizeof(filename), 0);

    file = fopen(filename, "wb");
    if (file == NULL) {
        perror("Error opening file for writing");
        return;
    }

    while ((bytesRead = recv(client_socket, buffer, sizeof(buffer), 0)) > 0) {
        fwrite(buffer, 1, bytesRead, file);
    }

    fclose(file);
    printf("File '%s' received successfully.\n", filename);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    if ((server_socket = socket (AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons (PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error binding socket");
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, 5) == -1) {
        perror("Error listening for connections");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    if ((client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len)) == -1){
        perror("Error accepting connection");
        exit(EXIT_FAILURE);
    }

    printf("Connection established with client\n");

    while (1) {
        char buffer[MAX_BUFFER_SIZE];
        memset(buffer, 0, sizeof(buffer));
        recv(client_socket, buffer, sizeof(buffer), 0);

        if (strcmp(buffer, "exit\n") == 0) {
            printf("Client has exited the chat\n");
            break;
        } else if (strcmp(buffer, "file\n") == 0) {
            handleFileTransfer(client_socket);
        } else {
            printf("Client: %s", buffer);
            printf("Enter a message to send to the client (type 'exit' to end): ");
            fgets(buffer, sizeof(buffer), stdin);
            send(client_socket, buffer, strlen(buffer), 0);
        }
    }

    close(client_socket);
    close(server_socket);
    return 0;
}
