#include "request.h"
#ifndef RESPONSE_H
#define RESPONSE_H
    void handleGetRequest(struct RequestLine *request, struct Headers* head);
    void handlePostRequest(struct RequestLine *request, struct Headers* head);
#endif