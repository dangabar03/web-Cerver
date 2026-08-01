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

// RFC9112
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

struct Headers
{
    char *headerKey;
    char *headerValue;
    struct Headers *next;
};

void freeList(struct Headers *head)
{
    while (head != NULL)
    {
        free(head->headerKey);
        free(head->headerValue);
        struct Headers *node = head->next;
        free(head);
        head = node;
    }
}

void printListHeaders(struct Headers *head)
{
    if (head == NULL)
    {
        printf("\nLIST OF HEADERS IS EMPTY\n");
        return;
    }

    while (head != NULL)
    {
        printf("%s: %s\n", head->headerKey, head->headerValue);
        head = head->next;
    }
}

static struct Headers *addHeader(char *key, char *value, struct Headers *head)
{
    struct Headers *node = (struct Headers *)malloc(sizeof(struct Headers));
    node->headerKey = strdup(key);     // pravi rezervnu kopiju ne heap-u (SEE man strdup)
    node->headerValue = strdup(value); // potrebno zarad lakseg free-a
    node->next = head;

    return node;
}

void getHeaders(char *buff, int index)
{
    struct Headers *head = NULL;
    int ix = index;

    while (1)
    {
        if (buff[ix] == '\r')
        {
            break;
        }

        int colonIndex = 0, counterToColon = 0;

        // idemo do dvotacke
        for (int i = ix;; ++i)
        {
            if (buff[i] == ':')
            {
                colonIndex = i;
                break;
            }
            ++counterToColon;
        }

        int keyLen = colonIndex - ix;

        // po RFC9112 ne sme da postoji whitespace pre :
        if (buff[colonIndex - 1] == ' ' || buff[colonIndex - 1] == '\t')
        {
            printf("\nINVALID HEADER\nTrailing whitespace\n");
            exit(-1);
        }

        // idemo do \r\n
        int startOfValue = colonIndex + 1;
        int endOfValue;
        for (int j = startOfValue;; ++j)
        {
            if (buff[j] == '\r')
            {
                endOfValue = j;
                break;
            }
        }

        int valueLen = endOfValue - startOfValue;

        char key[keyLen + 1], value[valueLen + 1];
        // fill key
        for (int x = 0; x < keyLen; ++x)
        {
            key[x] = buff[ix++];
        }

        key[keyLen] = '\0';

        // fill value
        for (int y = 0; y < valueLen; ++y)
        {
            value[y] = buff[startOfValue++];
        }

        value[valueLen] = '\0';

        // printf("\nYour header: {%s: %s}\n", key, value);
        head = addHeader(key, value, head);

        ix = endOfValue + 2;
    }
    printListHeaders(head);
    freeList(head);
}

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
        printf("METHOD IS GET!\n");//obradi logiku za body
    }
    else if (strcmp(method, "POST") == 0)
    {
        req.method = POST;
        printf("METHOD IS POST\n");//obradi logiku za body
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

    // printf("\n****************HTTP REQUEST STRUCUTURE********************\n");
    // printf("\nMETHOD: %d PATH: %s VERSION: %s\n", req.method, req.path, req.httpVersion);

    getHeaders(mainBuffer, z + 2);
}

void addToBuffer(char *buffer, ssize_t read, int l)
{
    for (int i = l; i < read; ++i)
    {
        mainBuffer[i] = buffer[i];
    }
}

void readMessage(int connectionfd)
{
    char buff[SIZE_OF_BUFFER];

    do 
    {
        printf("\nSERVER READING...\n");
        ssize_t successRead = read(connectionfd, buff, SIZE_OF_BUFFER - 1);

        printf("\n\n\n\n\nBYTES READ: %zd\n\n\n\n\n\n", successRead);
        buff[successRead] = '\0';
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
    }while (strstr(buff, "\r\n\r\n") == NULL);

    parseRequestLine(mainBuffer, strlen(mainBuffer));
}

int main()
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
