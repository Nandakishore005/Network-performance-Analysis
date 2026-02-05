#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sockfd, clientSock;
    char buffer[2048];
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t clientLen = sizeof(clientAddr);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(5000);

    bind(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(sockfd, 5);

    printf("Server running... Waiting for client.\n");

    clientSock = accept(sockfd, (struct sockaddr*)&clientAddr, &clientLen);
    printf("Client connected!\n");

    while (1) {
        int n = recv(clientSock, buffer, sizeof(buffer), 0);
        if (n <= 0) break;
        send(clientSock, buffer, n, 0);
    }

    close(clientSock);
    close(sockfd);
    return 0;
}
