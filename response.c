#include "response.h"
#include "request.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <stdlib.h>

char *findValue(struct Headers *head, char *key)
{
    while (head != NULL)
    {
        if (strcmp(head->headerKey, key) == 0)
        {
            return head->headerValue;
        }
        head = head->next;
    }
    return "";
}

char *statusDescription(Status status)
{
    // Change to switch
    if (status == 200)
        return "OK";
    if (status == 400)
        return "Bad Request";
    if (status == 404)
        return "Not Found";
    if (status == 403)
        return "Forbidden";
}

int checkPath(char *path, int connectionfd, struct RequestLine *request)
{
    for (int i = 0; i < strlen(path); ++i)
    {
        if (path[i] == '.' && path[i + 1] == '.')
        {
            struct Response r = {
                .version = request->httpVersion,
                .statusCode = 403,
                .statusMessage = statusDescription(403),
            };

            char response[500];
            snprintf(response, sizeof(response),
                     "%s %d %s\r\nContent-Type: text/plain\r\nContent-Length: 13\r\n\r\n403 Forbidden",
                     r.version, r.statusCode, r.statusMessage);

            write(connectionfd, response, strlen(response));
            return -1;
        }
    }
    return 0;
}

void handleGetRequest(struct RequestLine *request, struct Headers *head, int connectionfd)
{
    struct stat buffer;
    char *path = request->path;
    int traversalPath = checkPath(path, connectionfd, request);
    if(traversalPath == -1) {
        return;
    }
    char pathStatic[255];
    strcpy(pathStatic, "./static");
    strcat(pathStatic, path);

    int signal = stat(pathStatic, &buffer);
    off_t size = buffer.st_size;

    if (signal == 0)
    {
        FILE *fptr;
        fptr = fopen(pathStatic, "r");
        if (fptr == NULL)
        {
            printf("\nCOULDN'T OPEN THE FILE\n");
            exit(-1);
        }

        char contents[size];
        fread(contents, 1, size, fptr);
        contents[size] = '\0'; // terminating null
        printf("\n\n\n%s\n\n\n", contents);
        fclose(fptr);

        struct Response r = {
            .version = request->httpVersion,
            .statusCode = OK,
            .statusMessage = statusDescription(200)};

        char response[500];
        snprintf(response, sizeof(response),
                 "%s %d %s\r\nContent-Type: %s\r\nContent-Length: %ld\r\n\r\n",
                 r.version, r.statusCode, r.statusMessage, "text/html", size);

        write(connectionfd, response, strlen(response));
        write(connectionfd, contents, size);
    }
    else
    {
        struct Response r = {
            .version = request->httpVersion,
            .statusCode = 404,
            .statusMessage = statusDescription(404),
        };

        char response[500];
        snprintf(response, sizeof(response),
                 "%s %d %s\r\nContent-Type: text/plain\r\nContent-Length: 13\r\n\r\n404 Not Found",
                 r.version, r.statusCode, r.statusMessage);

        write(connectionfd, response, strlen(response));
    }
}

// TODO: POST request
void handlePostRequest(struct RequestLine *request, struct Headers *head, int connectionfd)
{
    printf("\nHello from `handlePostRequest` function.\n");
}