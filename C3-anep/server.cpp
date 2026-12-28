#include <algorithm>
#include <arpa/inet.h>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <unistd.h>

using namespace std;

const int BUFFER_SIZE = 1024;

void handleClient(int clientSock, sockaddr_in clientAddr) {
    char buffer[BUFFER_SIZE];
    char clientIp[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &clientAddr.sin_addr, clientIp, sizeof(clientIp));
    string client = string(clientIp) + ":" + to_string(ntohs(clientAddr.sin_port));

    cout << "[+] Client connected from " << client << " (PID: " << getpid() << ")" << endl;

    string pending;
    while (true) {
        int bytesRead = recv(clientSock, buffer, BUFFER_SIZE, 0);
        if (bytesRead <= 0) {
            cout << "[-] Client " << client << " disconnected." << endl;
            break;
        }
        pending.append(buffer, bytesRead);

        
        size_t pos;
        while ((pos = pending.find('\n')) != string::npos) {
            string text = pending.substr(0, pos);
            pending.erase(0, pos + 1);
            if (!text.empty() && text.back() == '\r') text.pop_back();

            cout << "[" << client << "] Received: \"" << text << "\"" << endl;
            reverse(text.begin(), text.end());
            cout << "[" << client << "] Sending back: \"" << text << "\"" << endl;

            text += "\n";
            send(clientSock, text.c_str(), text.size(), MSG_NOSIGNAL);
        }
    }
    close(clientSock);
}

int main() {
    
    signal(SIGCHLD, SIG_IGN);

    int port;
    cout << "Enter listening port number: ";
    if (!(cin >> port) || port < 1024 || port > 65535) {
        cerr << "Invalid port number" << endl;
        return 1;
    }

    int serverSock = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSock < 0) { perror("Socket failed"); return 1; }

    
    int opt = 1;
    setsockopt(serverSock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in serverAddr = {};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(port);

    if (::bind(serverSock, (sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("Bind failed");
        return 1;
    }
    if (listen(serverSock, 5) < 0) { perror("Listen failed"); return 1; }
    cout << "[*] C++ Server listening on port " << port << "..." << endl;

    while (true) {
        sockaddr_in clientAddr = {};
        socklen_t addrLen = sizeof(clientAddr);
        int clientSock = accept(serverSock, (sockaddr*)&clientAddr, &addrLen);
        if (clientSock < 0) continue;

        pid_t pid = fork();
        if (pid == 0) {           
            close(serverSock);
            handleClient(clientSock, clientAddr);
            exit(0);
        }
        if (pid < 0) perror("Fork failed");
        close(clientSock);        
    }
}
