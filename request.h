#ifndef REQUEST_H
#define REQUEST_H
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
};

struct Headers
{
    char *headerKey;
    char *headerValue;
    struct Headers *next;
};

void freeList(struct Headers *head);
void printListHeaders(struct Headers *head);
struct Headers *addHeader(char *key, char *value, struct Headers *head);
void getHeaders(char *buff, int index, struct RequestLine *initRequest, int connectionfd);
void parseRequestLine(char *buff, int n, struct RequestLine *req, int connectionfd);
#endif