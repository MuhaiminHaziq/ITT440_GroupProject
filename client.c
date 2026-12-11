#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024

int main() {
    int sock, port;
    char server_ip[64];
    char message[BUFFER_SIZE], reply[BUFFER_SIZE];
    struct sockaddr_in server_addr;

    printf("Enter Server IP address: ");
    scanf("%63s", server_ip);
    printf("Enter Server Port number: ");
    scanf("%d", &port);
    getchar(); // Consume leftover newline from scanf

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) { perror("Socket creation failed"); exit(1); }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        perror("Invalid IP address");
        exit(1);
    }

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(1);
    }
    printf("[+] Connected to server %s:%d\n", server_ip, port);

    while (1) {
        printf("\nEnter message (or type 'exit' to quit): ");
        if (!fgets(message, BUFFER_SIZE - 2, stdin)) break;

        message[strcspn(message, "\r\n")] = '\0';
        if (strcmp(message, "exit") == 0) break;

        strcat(message, "\n");
        send(sock, message, strlen(message), 0);

        memset(reply, 0, BUFFER_SIZE);
        int bytes = recv(sock, reply, BUFFER_SIZE - 1, 0);
        if (bytes <= 0) {
            printf("[-] Server closed connection.\n");
            break;
        }
        reply[strcspn(reply, "\r\n")] = '\0';
        printf("Server reply: %s\n", reply);
    }

    close(sock);
    printf("[*] Connection terminated.\n");
    return 0;
}

#testttt second attempt
