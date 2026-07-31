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


//RFC9112
/*The normal procedure for parsing an HTTP message
 is to read the start-line into a structure, read
 each header field line into a hash table by field
  name until the empty line, and then use the parsed
   data to determine if a message body is expected.*/

static char mainBuffer[SIZE_OF_BUFFER];
static int length = 0;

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
    int z = 0;
    // // prvi razmak
    int countToFirstSpace = 0;
    for (int i = 0; i < n; ++i)
    {
        if (buff[i] == ' ')
        {
            z = i;
            break;
        }
        ++countToFirstSpace;
    }

    if (countToFirstSpace == 0)
    {
        printf("\nNOT VALID\n");
    }

    char method[countToFirstSpace + 1];

    for (int i = 0; i < countToFirstSpace; ++i)
    {
        method[i] = buff[i];
    }

    // mozda ne treba ovo
    method[countToFirstSpace] = '\0';

    if (strcmp(method, "GET") == 0)
    {
        req.method = GET;
        printf("METHOD IS GET!\n");
    }
    else if (strcmp(method, "POST") == 0)
    {
        req.method = POST;
        printf("METHOD IS POST\n");
    }
    else
    {
        printf("\nYou didn't provide valid request METHOD\n");
    }

    // Requested resource
    countToFirstSpace = 0;
    int st = z;
    for (int j = z + 1; j < n; j++)
    {
        if (buff[j] == ' ')
        {
            z = j;
            break;
        }
        ++countToFirstSpace;
    }

    if (countToFirstSpace == 0)
    {
        printf("\nNOT VALID\n");
    }

    char path[countToFirstSpace + 1];
    for (int j = 0; j < countToFirstSpace; ++j)
    {
        path[j] = buff[++st];
    }
    path[countToFirstSpace] = '\0';
    req.path = path;

    // HTTP version
    int countCRLF = 0;
    int start = z;
    for (int x = z + 1; x < n; x++)
    {
        if (buff[x] == '\r')
        {
            z = x;
            break;
        }
        ++countCRLF;
    }

    char httpVersion[countCRLF + 1];
    for (int x = 0; x < countCRLF; ++x)
    {
        httpVersion[x] = buff[++start];
    }

    httpVersion[countCRLF] = '\0';
    req.httpVersion = httpVersion;




    printf("\n****************HTTP REQUEST STRUCUTURE********************\n");
    printf("\nMETHOD: %d PATH: %s VERSION: %s\n", req.method, req.path, req.httpVersion);
}

void addToBuffer(char *buffer, ssize_t read, int l)
{
    for (int i = l; i < read; ++i)
    {
        // printf("%c->", buffer[i]);
        mainBuffer[i] = buffer[i];
    }
}

void readMessage(int connectionfd)
{
    char buff[SIZE_OF_BUFFER];

    while (strstr(buff, "\r\n\r\n") == NULL)
    {
        printf("\nSERVER READING...\n");
        ssize_t successRead = read(connectionfd, buff, SIZE_OF_BUFFER);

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
            addToBuffer(buff, successRead, length);
        }
        // printf("Client sent: \n%s\n", buff);
    }
    printf("\n**************MAIN BUFFER***************\n");
    printf("%s", mainBuffer);
    printf("\n****************************************\n");

    parseRequestLine(mainBuffer, strlen(mainBuffer));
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
