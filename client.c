#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 4096


int main(void) {
    int client_socket;
    struct sockaddr_in server_address;
    char filename[256];
    char response[BUFFER_SIZE];
    ssize_t bytes_received;

    client_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (client_socket < 0) {
        perror("Socket creation failed");
        return 1;
    }

    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);

    if (inet_pton(AF_INET, "127.0.0.1",
                  &server_address.sin_addr) <= 0) {
        printf("Invalid server address.\n");
        close(client_socket);
        return 1;
    }

    if (connect(client_socket,
                (struct sockaddr *)&server_address,
                sizeof(server_address)) < 0) {
        perror("Connection failed");
        close(client_socket);
        return 1;
    }

    printf("Enter filename: ");

    if (fgets(filename, sizeof(filename), stdin) == NULL) {
        close(client_socket);
        return 1;
    }

    filename[strcspn(filename, "\n")] = '\0';

    if (strlen(filename) == 0 ||
        strlen(filename) >= sizeof(filename) - 1) {
        printf("Invalid filename.\n");
        close(client_socket);
        return 1;
    }

    strcat(filename, "\n");

    if (send(client_socket, filename,
             strlen(filename), 0) < 0) {
        perror("Failed to send request");
        close(client_socket);
        return 1;
    }

    printf("\nServer response:\n");

    while ((bytes_received = recv(client_socket,
                                  response,
                                  sizeof(response) - 1,
                                  0)) > 0) {
        response[bytes_received] = '\0';
        printf("%s", response);
    }

    if (bytes_received < 0) {
        perror("Error receiving response");
    }

    close(client_socket);

    return 0;
}
