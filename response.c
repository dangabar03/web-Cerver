#include "response.h"
#include "request.h"
#include <stdio.h>

void handleGetRequest(struct RequestLine *request, struct Headers* head)
{
    printf("\nHello from `handleGetRequest` function.\n");
    printf("%dMETODAAAAAAAAAMM", request->method);
}

void handlePostRequest(struct RequestLine *request, struct Headers* head)
{
    printf("\nHello from `handlePostRequest` function.\n");
}