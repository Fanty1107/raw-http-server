#include "fynet.h"

char *get_html(const char *path){
    FILE *file = fopen(path, "r");
    if(fseek(file, 0L, SEEK_END) != 0){
        fprintf(stderr, "Error in determinate file size\n");
        fclose(file);
        abort();
    }
    long size = ftell(file);
    if (size < 0 || fseek(file, 0, SEEK_SET) != 0) {
        return NULL;
    }
    char *buffer = (char *)malloc((size_t)size);
    if (buffer == NULL) {
        return NULL;
    }

    size_t counter = fread(buffer, 1, (size_t)size, file);
    if(counter != (size_t)size){
        fprintf(stderr, "Error in reading a file\n");
        abort();
    }
    return buffer;
}

int main(int argc, char **argv){
    if(argc < 2){
        printf("Enter one .html file\n");
        return 1;
    }
    const char *http_body = get_html(argv[1]);

char http_response[1512];
snprintf(
    http_response,
    sizeof(http_response),
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: text/html\r\n"
    "Content-Length: %zu\r\n"
    "Connection: close\r\n"
    "\r\n"
    "%s",
    strlen(http_body),
    http_body
);
    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family   = AF_INET;     /* IPv4 */
    hints.ai_socktype = SOCK_STREAM; /* TCP */
    hints.ai_flags = AI_PASSIVE;

    struct addrinfo* server_info;
    _getaddrinfo(HOST, PORT, &hints, &server_info);
    const int sockfd = _socket(server_info);
    _bind(sockfd, server_info);
    _listen(sockfd, 10);
    printf("Listen on %s:%s\n", HOST, PORT);
    fflush(stdout);

    while (TRUE) {
        const int socket_connec = _accept(sockfd, NULL, NULL);
        ServerInfo svInfo = fill_server_info(socket_connec, server_info);

        server_loop(&svInfo, http_response);

        close(socket_connec);
    }

    freeaddrinfo(server_info);
    close(sockfd);
    return 0;
}
