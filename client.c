#include <stdio.h>
#include <sys/socket.h>
//#include <stdlib.h>
#include <netinet/in.h>
#include <arpa/inet.h>
// #include <errno.h>
#include <unistd.h>
#include <string.h>

#define PORT 42069
#define SIZE_OF_BUFFER 69

// CLIENT:
// Socket->Connect->Send/Receive
// Da bi mogao Connect moramo i ovde napraviti socketaddr_in(Internet Socket Address)

void sendMessage(int connectionfd)
{
    char buff[SIZE_OF_BUFFER];
    while (strcmp(buff, "exit") != 0)
    {
        fgets(buff, SIZE_OF_BUFFER, stdin);
        write(connectionfd, buff, strlen(buff));
    }
}

int main()
{
    printf("Client Cerver Connection!\n");

    struct sockaddr_in client_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr = inet_addr("127.0.0.1")};

    int socfd = socket(AF_INET, SOCK_STREAM, 0);
    if (socfd == -1)
    {
        printf("\nClient socket couldn't be initialized.\n");
    }
    else
    {
        printf("File descriptor for socket: %d\n", socfd);
    }

    int connection_result = connect(socfd, (struct sockaddr *)&client_addr, sizeof(client_addr));
    printf("Connection is success or no? %d\n", connection_result); // 0 for success

    sendMessage(socfd);
}
