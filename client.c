
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 4096
#define MAX_FILENAME 256

void error(const char *msg) {
    perror(msg);
    exit(0);
}

int main(int argc, char *argv[]) {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    struct hostent *server;
    char filename[MAX_FILENAME];
    char buffer[BUFFER_SIZE];
    
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <hostname> <port>\n", argv[0]);
        exit(0);
    }
    
    portno = atoi(argv[2]);
    
    /* Create socket */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("ERROR opening socket");
    
    printf("CLIENT: Socket created\n");
    
    /* Get server hostname */
    server = gethostbyname(argv[1]);
    if (server == NULL) {
        fprintf(stderr,"ERROR: No such host\n");
        exit(0);
    }
    
    printf("CLIENT: Connecting to %s:%d\n", argv[1], portno);
    
    /* Initialize server address structure */
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    memcpy(&serv_addr.sin_addr.s_addr, server->h_addr, server->h_length);
    serv_addr.sin_port = htons(portno);
    
    /* Connect to server */
    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0)
        error("ERROR connecting to server");
    
    printf("CLIENT: Connected to server\n");
    
    /* Get filename from user */
    printf("CLIENT: Enter filename to request: ");
    fgets(filename, MAX_FILENAME - 1, stdin);
    
    /* Remove trailing newline if present */
    size_t len = strlen(filename);
    if (len > 0 && filename[len-1] == '\n')
        filename[len-1] = '\0';
    
    /* Send filename to server */
    n = write(sockfd, filename, strlen(filename));
    if (n < 0)
        error("ERROR writing to socket");
    
    printf("CLIENT: Filename sent, waiting for file contents...\n");
    
    /* Receive file contents from server */
    printf("\n--- File Contents ---\n");
    while ((n = read(sockfd, buffer, BUFFER_SIZE)) > 0) {
        fwrite(buffer, 1, n, stdout);
    }
    printf("\n--- End of File ---\n");
    
    if (n < 0)
        error("ERROR reading from socket");
    
    close(sockfd);
    return 0;
}