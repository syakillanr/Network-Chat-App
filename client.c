#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_BUFFER_SIZE 1024

void sendFile(int server_socket, const char *filename) {
    FILE *file;
    size_t bytesRead;
    char buffer[MAX_BUFFER_SIZE];

    file = fopen(filename, "rb");
    if (file == NULL) {
        perror("Error opening file for reading");
        return;
    }

    send(server_socket, filename, strlen(filename), 0);

    while ((bytesRead = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        send(server_socket, buffer, bytesRead, 0);
    }

    fclose(file);
    printf("File '%s' sent successfully.\n", filename);
}

int main() {
    int client_socket;
    struct sockaddr_in server_addr;

    if ((client_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons (PORT);

    if (inet_pton (AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        exit(EXIT_FAILURE);
    }

    if (connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error connecting to server");
        exit(EXIT_FAILURE);
    }

    printf("Connected to server\n");

    while (1) {
        char buffer[MAX_BUFFER_SIZE];
        printf("Enter a message to send to the server (type 'exit' to end): ");
        fgets(buffer, sizeof(buffer), stdin);
        send(client_socket, buffer, strlen(buffer), 0);

        if (strcmp(buffer, "exit\n") == 0) {
            printf("Exiting the chat\n");
            break;
        } else if (strcmp(buffer, "file\n") == 0) {
            printf("Enter the filename to send: ");
            fgets(buffer, sizeof(buffer), stdin);
            buffer[strcspn (buffer, "\n")] = '\0';
            sendFile(client_socket, buffer);
        }

        memset(buffer, 0, sizeof(buffer));
        recv(client_socket, buffer, sizeof(buffer), 0);

        if (strcmp(buffer, "exit\n") == 0) {
            printf("Server has exited the chat\n");
            break;
        }
        printf("Server: %s", buffer);
    }

    close(client_socket);
    return 0;
}
