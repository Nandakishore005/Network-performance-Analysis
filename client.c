#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <arpa/inet.h>
#include <time.h>

double getTimeMs() {
    struct timeval t;
    gettimeofday(&t, NULL);
    return t.tv_sec * 1000.0 + t.tv_usec / 1000.0;
}

int main() {
    int sockfd;
    struct sockaddr_in serverAddr;
    char serverIP[50];

    printf("Enter Server IP: ");
    scanf("%s", serverIP);

    int packets, packetSize;
    printf("Enter number of packets: ");
    scanf("%d", &packets);
    printf("Enter packet size (bytes): ");
    scanf("%d", &packetSize);

    srand(time(NULL));
    char *data = malloc(packetSize);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(5000);
    inet_pton(AF_INET, serverIP, &serverAddr.sin_addr);

    connect(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    printf("Connected to server...\n");

    double totalRTT = 0, minRTT = 999999, maxRTT = 0;
    int lost = 0;

    double startTime = getTimeMs();
    memset(data, 'A', packetSize);

    for (int i = 1; i <= packets; i++) {
        int lossPercent = 10 + rand() % 21;
        if (rand() % 100 < lossPercent) {
            lost++;
            continue;
        }

        double t1 = getTimeMs();
        send(sockfd, data, packetSize, 0);
        int n = recv(sockfd, data, packetSize, 0);
        double t2 = getTimeMs();

        if (n <= 0) {
            lost++;
            continue;
        }

        double rtt = t2 - t1;
        totalRTT += rtt;
        if (rtt < minRTT) minRTT = rtt;
        if (rtt > maxRTT) maxRTT = rtt;

        printf("Packet %d: RTT = %.3f ms\n", i, rtt);
        usleep(200000);
    }

    double endTime = getTimeMs();
    double totalTimeSec = (endTime - startTime) / 1000.0;
    int received = packets - lost;

    double throughputMbps =
        (received * packetSize * 8.0) / (totalTimeSec * 1000000.0);

    printf("\n----- NETWORK PERFORMANCE REPORT -----\n");
    printf("Packets Sent     : %d\n", packets);
    printf("Packets Received : %d\n", received);
    printf("Packets Lost     : %d\n", lost);
    printf("Packet Loss      : %.2f %%\n", (lost * 100.0) / packets);

    if (received > 0)
        printf("Average RTT      : %.3f ms\n", totalRTT / received);

    printf("Minimum RTT      : %.3f ms\n", minRTT);
    printf("Maximum RTT      : %.3f ms\n", maxRTT);
    printf("Throughput       : %.3f Mbps\n", throughputMbps);

    close(sockfd);
    free(data);
    return 0;
}
