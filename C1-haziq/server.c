#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUFFER_SIZE 1024

void reverse_string(char *str) {
    int len = strlen(str);
    for (int i = 0; i < len / 2; i++) {
        char temp = str[i];
        str[i] = str[len - 1 - i];
        str[len - 1 - i] = temp;
    }
}

void handle_client(int client_sock, struct sockaddr_in client_addr) {
    char buffer[BUFFER_SIZE];
    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));
    int client_port = ntohs(client_addr.sin_port);

    printf("[+] Client connected from %s:%d (PID: %d)\n", client_ip, client_port, getpid());

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        int bytes_read = recv(client_sock, buffer, BUFFER_SIZE - 1, 0);
        if (bytes_read <= 0) {
            printf("[-] Client %s:%d disconnected.\n", client_ip, client_port);
            break;
        }

        // Strip trailing newline/carriage return
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if (strlen(buffer) == 0) continue;

        printf("[%s:%d] Received: \"%s\"\n", client_ip, client_port, buffer);
        reverse_string(buffer);
        printf("[%s:%d] Sending back: \"%s\"\n", client_ip, client_port, buffer);

        strcat(buffer, "\n");
        send(client_sock, buffer, strlen(buffer), 0);
    }
    close(client_sock);
}

int main() {
    int server_sock, client_sock, port;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Prevent zombie child processes
    signal(SIGCHLD, SIG_IGN);

    printf("Enter listening port number: ");
    if (scanf("%d", &port) != 1) return 1;

    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sock < 0) { perror("Socket failed"); exit(1); }

    int opt = 1;
    setsockopt(server_sock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(server_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        exit(1);
    }

    listen(server_sock, 5);
    printf("[*] C Server listening on port %d...\n", port);

    while (1) {
        client_sock = accept(server_sock, (struct sockaddr *)&client_addr, &addr_len);
        if (client_sock < 0) continue;

        if (fork() == 0) {
            close(server_sock);
            handle_client(client_sock, client_addr);
            exit(0);
        }
        close(client_sock);
    }
    close(server_sock);
    return 0;
}
