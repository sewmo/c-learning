#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WHOIS_DOMAIN "whois.arin.net"
#define PORT "43"
#define MAX_SERVER_MSG_LEN 4096

// Windows / Unix Dependencies
#ifdef _WIN32
    #pragma comment(lib, "ws2_32.lib")
    #include <winsock2.h>
    #include <ws2tcpip.h>
#elif __unix__
    #include <unistd.h>
    #include <arpa/inet.h>
    #include <sys/socket.h>
    typedef int SOCKET;
    #define INVALID_SOCKET -1
    typedef struct sockaddr_in SOCKADDR_IN;
    typedef struct sockaddr SOCKADDR;
    #define SOCKET_ERROR -1
#else
    #error "Unknown"
#endif

int main(int argc, char** argv) {

    char ipQuery[32];
    char query[64];
    char msgBuff[MAX_SERVER_MSG_LEN];

    if (argc > 1) {
        printf("Taking passed in argument as IP: %s\n", argv[1]);
        strcpy(ipQuery, argv[1]);
    } else {
        printf("Enter the IP you wish to query: ");
        scanf("%s", ipQuery);
    }

    snprintf(query, sizeof(query), "%s\r\n", ipQuery);

    printf("Length of IP: %d\n", strlen(query));

    WSADATA wsa;
    SOCKET mySocket;

    // Initialization of WSA:
    printf("Initializing Windows Sockets API (WSA)...\n");
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) {
        fprintf(stderr, "Failed to initialize. Error Code = %d", WSAGetLastError());
        return EXIT_FAILURE;
    }

    printf("Windows Sockets API (WSA) Initialized.\n");

    // Resolve domain to IP address:
    struct addrinfo hints, *res, *p;

    // Tells the resolver what kind of results are needed:
    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_UNSPEC;     // IPv4 or IPv6
    hints.ai_socktype = SOCK_STREAM; // TCP
    hints.ai_protocol = IPPROTO_TCP;

    int r = getaddrinfo(WHOIS_DOMAIN, PORT, &hints, &res);
    if (r != 0){
        fprintf(stderr, "Error in resolving domain to IP: %s\n", gai_strerrorA(r));
    }

    // Iteratively open sockets and attempt to establish connection to IP addresses (Domain may map to multiple IP addresses, hence the loop).
    for (p = res; p != NULL; p = p->ai_next) {
        SOCKET thisSock = socket(p->ai_family, p->ai_socktype, p->ai_protocol);
        printf("Socket protocol: %d", p->ai_protocol);
        if (thisSock == INVALID_SOCKET) continue;

        if (connect(thisSock, p->ai_addr, p->ai_addrlen) == 0) {
            printf("Socket has established connection to server.\n");

            printf("Querying IP to server.\n");
            if (send(thisSock, query, strlen(query), 0) < 0) {
                fprintf(stderr, "Failed to query IP.\n");
                return EXIT_FAILURE;
            }
            printf("Querying succeeded.\n");

            int bytes;
            int total = 0;

            printf("Receiving lookup data.\n");

            while (1) {
                bytes = recv(thisSock, msgBuff, sizeof(msgBuff) - 1, 0);

                if (bytes > 0) {
                    printf("Stream of %d bytes received.\n", bytes);
                    total += bytes;
                } else if (bytes == 0) {
                    printf("Connection terminated.\n");
                    break;
                } else {
                    printf("Failed to receive data.\n");
                    break;
                }

                if (total >= sizeof(msgBuff) - 1) {
                    printf("Buffer is full.\n");
                    break;
                }
            }

            msgBuff[total] = '\0';

            break;
        }

        closesocket(thisSock);
    }

    printf("Lookup succeeded.\n");

    printf("-----------------------------------------\n");
    printf("IP = %s", query);
    printf("Data = \n");
    printf("%s", msgBuff);

    freeaddrinfo(res);
    WSACleanup();

    printf("\n-----------------------------------------\n");
    printf("Press Enter to exit... ");
    getchar();
    getchar();

    return EXIT_SUCCESS;
}
