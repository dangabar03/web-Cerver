#include "response.h"
#include "request.h"
#include <stdio.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h> //za konvertovanje ipv4(.) u byte order
#include <unistd.h>
#include <string.h>
#include "response.h"
#include "request.h"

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

struct Headers *addHeader(char *key, char *value, struct Headers *head)
{
    struct Headers *node = (struct Headers *)malloc(sizeof(struct Headers));
    node->headerKey = strdup(key);     // pravi rezervnu kopiju ne heap-u (SEE man strdup)
    node->headerValue = strdup(value); // potrebno zarad lakseg free-a
    node->next = head;

    return node;
}

void getHeaders(char *buff, int index, struct RequestLine *initRequest, int connectionfd)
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

        // fix trailing whitespace in value
        int num = 1;
        for (int i = colonIndex + 1;; ++i)
        {
            if (buff[i] == ' ')
            {
                ++num;
            }else {
                break;
            }
        }

        // we advancing until \r
        int startOfValue = colonIndex + num;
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

        head = addHeader(key, value, head);

        ix = endOfValue + 2;
    }
    printListHeaders(head);

    if (initRequest->method == GET)
    {
        handleGetRequest(initRequest, head, connectionfd);
    }
    else if (initRequest->method == POST)
    {
        handlePostRequest(initRequest, head, connectionfd);
    }

    freeList(head);
}

void parseRequestLine(char *buff, int n, struct RequestLine *req, int connectionfd)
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
        req->method = GET;
    }
    else if (strcmp(method, "POST") == 0)
    {
        req->method = POST;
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
    req->path = path;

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
    req->httpVersion = httpVersion;

    printf("\n****************HTTP REQUEST STRUCUTURE********************\n");
    printf("\nMETHOD: %d PATH: %s VERSION: %s\n", req->method, req->path, req->httpVersion);

    getHeaders(buff, z + 2, req, connectionfd);
}