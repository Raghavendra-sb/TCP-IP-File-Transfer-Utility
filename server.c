
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 4096
#define MAX_FILENAME 256

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    char filename[MAX_FILENAME];
    char filebuffer[BUFFER_SIZE];
    struct sockaddr_in serv_addr, cli_addr;
    FILE *fp;
    int n, bytes_read;
    
    if (argc < 2) {
        fprintf(stderr, "ERROR: No port provided\nUsage: %s <port>\n", argv[0]);
        exit(1);
    }
    
    /* Create socket */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        error("ERROR opening socket");
    
    /* Initialize server address structure */
    memset(&serv_addr, 0, sizeof(serv_addr));
    portno = atoi(argv[1]);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);
    
    /* Bind socket to port */
    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0)
        error("ERROR on binding");
    
    /* Listen for incoming connections */
    listen(sockfd, 5);
    clilen = sizeof(cli_addr);
    
    printf("SERVER: Waiting for client on port %d...\n", portno);
    
    /* Accept connection */
    newsockfd = accept(sockfd, (struct sockaddr*)&cli_addr, &clilen);
    if (newsockfd < 0)
        error("ERROR on accept");
    
    printf("SERVER: Client connected from %s\n", inet_ntoa(cli_addr.sin_addr));
    
    /* Receive filename from client */
    memset(filename, 0, MAX_FILENAME);
    n = read(newsockfd, filename, MAX_FILENAME - 1);
    if (n < 0)
        error("ERROR reading from socket");
    
    printf("SERVER: Filename requested: %s\n", filename);
    
    /* Try to open and send file */
    fp = fopen(filename, "rb");
    if (fp != NULL) {
        printf("SERVER: File found! Transferring contents...\n");
        
        /* Send file contents */
        while ((bytes_read = fread(filebuffer, 1, BUFFER_SIZE, fp)) > 0) {
            n = write(newsockfd, filebuffer, bytes_read);
            if (n < 0) {
                error("ERROR writing to socket");
                break;
            }
        }
        
        fclose(fp);
        printf("SERVER: File transfer completed\n");
    } else {
        printf("SERVER: File not found!\n");
        const char *error_msg = "FILE_NOT_FOUND";
        write(newsockfd, error_msg, strlen(error_msg));
    }
    
    close(newsockfd);
    close(sockfd);
    return 0;
}