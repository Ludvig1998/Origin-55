// Домашнее задание №4 (задание №2).cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

// Домашнее задание №4(задание №1).cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#pragma once
#include <WinSock2.h>
#include <ws2tcpip.h>
#include <cstdlib>
#include <cstdio>
#include <iostream>
#include <string>
#include <thread>
#pragma comment(lib, "ws2_32.lib")

sockaddr_in servaddr;
int main()
{
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        printf("WSAStartup failed\n");
        return 1;
    }

    SOCKET sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == INVALID_SOCKET) {
        printf("socket creation failed: %d\n", WSAGetLastError());
        WSACleanup();
        return 1;
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080); // тот же порт, что у сервера
    inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr); // адрес сервера (localhost)

    if (connect(sockfd, (sockaddr*)&servaddr, sizeof(servaddr)) == SOCKET_ERROR) {
        printf("connect failed: %d\n", WSAGetLastError());
        closesocket(sockfd);
        WSACleanup();
        return 1;
    }

    printf("Connected to server.\n");

    std::string message;
    printf("Enter message: ");
    std::getline(std::cin, message);

    if (message.empty()) {
        message = "Hello from client";
    }


    int bytesSent = send(sockfd, message.c_str(), (int)message.size(), 0);
    if (bytesSent == SOCKET_ERROR) {
        printf("send failed: %d\n", WSAGetLastError());
        closesocket(sockfd);
        WSACleanup();
        return 1;
    }
    printf("Sent (%d bytes): %s\n", bytesSent, message.c_str());


    char buffer[1024];
    int bytesReceived = recv(sockfd, buffer, sizeof(buffer) - 1, 0);
    if (bytesReceived > 0) {
        buffer[bytesReceived] = '\0';
        printf("Server reply: %s\n", buffer);
    }
    else if (bytesReceived == 0) {
        printf("Server closed connection.\n");
    }
    else {
        printf("recv failed: %d\n", WSAGetLastError());
    }

    closesocket(sockfd);
    WSACleanup();
    return 0;
}




