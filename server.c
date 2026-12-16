
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <errno.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 4096
#define MAX_FILE_SIZE 2048

volatile sig_atomic_t server_running = 1;

void handle_signal(int signal_number) {
    (void)signal_number;
    server_running = 0;
}

int send_all(int socket_fd, const char *data, size_t length) {
    size_t total = 0;

    while (total < length) {
        ssize_t sent = send(socket_fd, data + total,
                            length - total, 0);
        if (sent <= 0) {
            return -1;
        }
        total += (size_t)sent;
    }

    return 0;
}

void handle_client(int client_fd) {
    char filename[256];
    char response[BUFFER_SIZE];
    char file_content[MAX_FILE_SIZE + 1];

    size_t received = 0;

    while (received < sizeof(filename) - 1) {
        ssize_t n = recv(client_fd, filename + received, 1, 0);

        if (n <= 0) {
            return;
        }

        if (filename[received] == '\n') {
            break;
        }

        received++;
    }

    filename[received] = '\0';

    if (received == 0 ||
        strchr(filename, '/') != NULL ||
        strstr(filename, "..") != NULL) {
        snprintf(response, sizeof(response),
                 "ERROR: Invalid filename.\n");
        send_all(client_fd, response, strlen(response));
        return;
    }

    FILE *file = fopen(filename, "rb");

    if (file == NULL) {
        snprintf(response, sizeof(response),
                 "ERROR: File not found.\n");
        send_all(client_fd, response, strlen(response));
        return;
    }

    size_t file_size = fread(file_content, 1,
                             MAX_FILE_SIZE + 1, file);
    fclose(file);

    if (file_size > MAX_FILE_SIZE) {
        snprintf(response, sizeof(response),
                 "ERROR: File exceeds 2048 characters.\n");
        send_all(client_fd, response, strlen(response));
        return;
    }

    file_content[file_size] = '\0';

    snprintf(response, sizeof(response),
             "SUCCESS\n%s", file_content);

    send_all(client_fd, response, strlen(response));
}

int main(void) {
    int server_fd, client_fd;
    struct sockaddr_in address;
    int opt = 1;

    signal(SIGINT, handle_signal);
    signal(SIGTERM, handle_signal);
    signal(SIGPIPE, SIG_IGN);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (server_fd < 0) {
        perror("Socket creation failed");
        return 1;
    }

    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address,
             sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        return 1;
    }

    if (listen(server_fd, 5) < 0) {
        perror("Listen failed");
        close(server_fd);
        return 1;
    }

    printf("Server listening on port %d...\n", PORT);

    while (server_running) {
        client_fd = accept(server_fd, NULL, NULL);

        if (client_fd < 0) {
            if (errno == EINTR) {
                continue;
            }
            perror("Accept failed");
            break;
        }

        printf("Client connected.\n");
        handle_client(client_fd);
        close(client_fd);
        printf("Request completed.\n");
    }

    close(server_fd);
    printf("Server shut down gracefully.\n");

    return 0;
}
