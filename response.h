#include "request.h"
#ifndef RESPONSE_H
#define RESPONSE_H
typedef enum
{
    OK = 200,
    BAD_REQUEST = 400,
    NOT_FOUND = 404,
    FORBIDDEN = 403
} Status;
struct Response
{
    char *version;
    Status statusCode;
    char *statusMessage;
};
void handleGetRequest(struct RequestLine *request, struct Headers *head, int connectionfd);
void handlePostRequest(struct RequestLine *request, struct Headers *head, int connectionfd);
#endif