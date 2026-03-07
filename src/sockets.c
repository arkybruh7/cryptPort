#include <stdio.h>
#include <stdlib.h>

#include <winsock2.h>
#include <ws2tcpip.h>
int main()
{
    WSADATA wsaDATA;                               // WSADATA is struct that stores info avt winsock version
    if (WSAStartup(MAKEWORD(2, 2), &wsaDATA) != 0) // activates winsock, MAKEWORD(2,2) requests version 2.2
    {
        printf("WSA startup failed");
        return 1; // stops program
    }
    SOCKET serversocket = socket(AF_INET, SOCK_STREAM, 0); // AF_NET is macro that represents (2) that is IPv4 , SOCK_STREAM macro for (1) = TCP , 0 = default protocol
    {
        if (serversocket == INVALID_SOCKET)
        {
            printf("Socket Creation Failed ");
            WSACleanup();
            return 1;
        }
    }

    // struct sockaddr_in {
    // short          sin_family;   // Address family (AF_INET for IPv4)
    // unsigned short sin_port;     // Port number (16-bit)
    // struct in_addr sin_addr;     // IP address
    // char           sin_zero[8];  // Padding, not used
    // };

    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(serversocket, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR)
    {
        printf("Bind failed\n");
        closesocket(serversocket);
        WSACleanup();
        return 1;
    }

    if (listen(serversocket, 1) == SOCKET_ERROR)
    {
        printf("Listen Failed\n");
        closesocket(serversocket);
        WSACleanup();
        return 1;
    }

    printf("Server listening on port 8080.....\n");

    SOCKET clientSocket = accept(serversocket, NULL, NULL);
    if (clientSocket == INVALID_SOCKET)
    {
        printf("Accept Failed\n");
        closesocket(serversocket);
        WSACleanup();
        return 1;
    }
    printf("Client Connected\n");
    char buffer[1024];
    int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);
    if (bytesReceived > 0)
    {
        buffer[bytesReceived] = '\0'; // Null-terminate for printf
        printf("Client says: %s\n", buffer);
        send(clientSocket, buffer, bytesReceived, 0);
        printf("Echoed message back to client.\n");
        send(clientSocket, buffer, bytesReceived, 0);
        printf("Echoed message back to client.\n");
    }
}