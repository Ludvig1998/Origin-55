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
	WSAStartup(MAKEWORD(2, 2), &wsaData);
	SOCKET  sockfd = socket(AF_INET, SOCK_STREAM, 0);
	if (sockfd == INVALID_SOCKET) {
		printf("socket creation failed\n");
		WSACleanup();
		return 1;
	}
	int opt = 1;
	setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, (const char*)&opt, sizeof(opt));

	memset(&servaddr, 0, sizeof(servaddr));

	servaddr.sin_family = AF_INET;          
	servaddr.sin_port = htons(8080);        
	servaddr.sin_addr.s_addr = INADDR_ANY;

	int bindResult = bind(sockfd, (sockaddr*)&servaddr, sizeof(servaddr));

	if (bindResult == SOCKET_ERROR) 
	{
		printf("bind failed: %d\n", WSAGetLastError());
		closesocket(sockfd);
		WSACleanup();
		return 1;
	}
	if (listen(sockfd, SOMAXCONN) == SOCKET_ERROR) {
		printf("listen failed: %d\n", WSAGetLastError());
		closesocket(sockfd);
		WSACleanup();
		return 1;
	}


	SOCKET clientSocket = accept(sockfd, nullptr, nullptr);
	if (clientSocket == INVALID_SOCKET) {
		printf("accept failed: %d\n", WSAGetLastError());
		closesocket(sockfd);
		WSACleanup();
		return 1;
	}

	char buffer[1024];
	int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
	if (bytesReceived > 0) {
		buffer[bytesReceived] = '\0';
		printf("Client sent: %s\n", buffer);

		const char* reply = "Hello from server";
		send(clientSocket, reply, (int)strlen(reply), 0);
		printf("Reply sent.\n");
	}

	closesocket(clientSocket);
	closesocket(sockfd);
	WSACleanup();
	return 0;
}
