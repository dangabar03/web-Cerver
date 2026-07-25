#include <stdio.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h> //za konvertovanje ipv4(.) u byte order
#include <unistd.h>
#include <string.h>
// SERVER:
// Socket->Bind->Listen->Accept->Send/Receive

#define PORT 42069 // unsigned short(65000+)
#define SIZE_OF_BUFFER 69

void readMessage(int connectionfd) {
    char buff[SIZE_OF_BUFFER];
    read(connectionfd, buff, SIZE_OF_BUFFER);
    printf("\nSERVER READING...\n");
    printf("Client sent: %s", buff);
}

int main(int argc, char *argv[])
{
    printf("Web Cerver!\n");

    struct sockaddr_in lis_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),      // Short
        .sin_addr = htonl(INADDR_ANY) // Long
    };

    int socfd = socket(AF_INET, SOCK_STREAM, 0);
    int conn = bind(socfd, (struct sockaddr *)&lis_addr, sizeof(lis_addr));
    if (conn == -1)
    {
        printf("\nFailed to bind to address.\n");
        exit(-1);
    }

    int lis = listen(socfd, 2); // backlog je broj max request-ova
    if (lis == 0)
    {
        printf("Listening on port %d...", PORT);
    }

    socklen_t len = sizeof(lis_addr);

    int connectionfd = accept(socfd, (struct sockaddr *)&lis_addr, &len);

    if (connectionfd < 0)
    {
        printf("server accept failed...\n");
        exit(-1);
    }
    else
        printf("server accept the client...\n");

    readMessage(connectionfd);
}


