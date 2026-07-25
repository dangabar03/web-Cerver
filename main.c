#include <stdio.h>
#include <sys/socket.h>
#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h>//za konvertovanje ipv4(.) u byte order
#include <errno.h>

#define PORT 42069

int main(int argc, char *argv[])
{
    printf("Web Cerver!\n");

    struct sockaddr_in lis_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),//Short
        .sin_addr = htonl(INADDR_ANY)//Long
    };

    int soc = socket(AF_INET, SOCK_STREAM, 0);
    int conn = bind(soc, (struct sockaddr*)&lis_addr, sizeof(lis_addr));
    if(conn == -1) {
        printf("\nFailed to bind to address.\n");
        exit(-1);
    }

    int lis = listen(soc, 128);
    if(lis == 0) {
        printf("Listening on port %d...", PORT);
    }


    //client side


    return 0;
}