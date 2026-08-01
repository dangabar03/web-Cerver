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
}

void handleGetRequest(struct RequestLine *request, struct Headers *head, int connectionfd)
{
    struct stat buffer;
    char *path = request->path;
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

        struct Response r =
            {
                .version = request->httpVersion,
                .statusCode = OK,
                .statusMessage = statusDescription(r.statusCode)};

        char response[500];
        snprintf(response, sizeof(response),
                 "%s %d %s\r\nContent-Type: %s\r\nContent-Length: %ld\r\n\r\n",
                 r.version, r.statusCode, r.statusMessage, "text/html", size);

        write(connectionfd, response, strlen(response));
        write(connectionfd, contents, size);
    }
    else
    {
        printf("\nNOT VALID PATH\n");
        exit(-1);
    }
}

void handlePostRequest(struct RequestLine *request, struct Headers *head, int connectionfd)
{
    printf("\nHello from `handlePostRequest` function.\n");
}