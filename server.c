#include <stdio.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h> //za konvertovanje ipv4(.) u byte order
#include <unistd.h>
#include <string.h>
#include "response.h"
#include "request.h"

#define PORT 42069 // unsigned short(65000+)
#define SIZE_OF_BUFFER 200


void readMessage(int connectionfd)
{
    char buff[SIZE_OF_BUFFER];
    ssize_t total = 0;
    struct RequestLine req; // postojace sve dok postoji read konekcija
    // zato je pogodno da ga ovde definisem

    do
    {
        printf("\nSERVER READING...\n");
        ssize_t successRead = read(connectionfd, &buff[total], SIZE_OF_BUFFER - 1 - total);

        if (successRead == -1)
        {
            printf("\nERROR READING THE STREAM\n");
            exit(-1);
        }
        else if (successRead == 0)
        {
            printf("\nPROGRAM REACHED EOF\n");
            exit(-1);
        }
        else if (successRead > 0)
        {
            total += successRead;
            buff[total] = '\0';
        }
    } while (strstr(buff, "\r\n\r\n") == NULL);

    parseRequestLine(buff, total, &req, connectionfd);
}

int main(void)
{
    printf("Web Cerver!\n");

    struct sockaddr_in lis_addr;
    lis_addr.sin_family = AF_INET;
    lis_addr.sin_port = htons(PORT);            // Short
    inet_aton("127.0.0.1", &lis_addr.sin_addr); // htonl(INADDR_ANY) // Long PROMENI

    int socfd = socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(socfd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int)); // vidi ovo za int
    int conn = bind(socfd, (struct sockaddr *)&lis_addr, sizeof(lis_addr));
    if (conn == -1)
    {
        printf("\nFailed to bind to address.\n");
        exit(-1);
    }

    int lis = listen(socfd, 15); // backlog je broj max request-ova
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
    close(connectionfd);
}
