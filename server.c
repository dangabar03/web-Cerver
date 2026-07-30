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
#define SIZE_OF_BUFFER 200

enum Method
{
    GET,
    POST,
};

struct RequestLine
{
    enum Method method;
    char *path;
    char *httpVersion;
} req;

void parseRequestLine(char *buff, int n)
{
    // // prvi razmak
    int countToSpace = 0;
    for (int i = 0; i < n; i++)
    {
        if (buff[i] == ' ')
        {
            break;
        }
	++countToSpace;
    }


    char method[countToSpace + 1];

    for (int i = 0; i < countToSpace; ++i) {
	method[i] = buff[i];
    }

    
    if(strcmp(method, "GET") == 0) {
        req.method = GET;
        printf("METHOD IS GET!\n");
    }else if(strcmp(method, "POST") == 0) {
        req.method = POST;
        printf("METHOD IS POST\n");
    }else {
        perror("\nYou didn't provide valid request METHOD\n");
    }



    // Requested resource
    // TODO

    // HTTP version
    // TODO
}

void readMessage(int connectionfd)
{
    char buff[SIZE_OF_BUFFER];

    do
    {
        printf("\nSERVER READING...\n");
        read(connectionfd, buff, SIZE_OF_BUFFER);
        printf("Client sent: \n%s\n", buff);
        
        parseRequestLine(buff, strlen(buff));

        printf("SERVER RETURNING: ");
        fgets(buff, SIZE_OF_BUFFER, stdin);
        write(connectionfd, buff, strlen(buff));
    } while (strcmp(buff, "exit") != 0);
}

int main()
{
    printf("Web Cerver!\n");

    struct sockaddr_in lis_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),           // Short
        .sin_addr = inet_addr("127.0.0.1") // htonl(INADDR_ANY) // Long PROMENI
    };

    int socfd = socket(AF_INET, SOCK_STREAM, 0);
    setsockopt(socfd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int));//vidi ovo za int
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
