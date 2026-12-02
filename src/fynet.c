#include "fynet.h"
#include <errno.h>

ServerInfo fill_server_info(int socket_con, struct addrinfo *addr_info){
    return (ServerInfo){.sock_con = socket_con, .add_info = addr_info, .total_recv=0};
}

void _getaddrinfo(const char *ip_num, const char *port, struct addrinfo *hints, struct addrinfo **addptr){
    const int status = getaddrinfo(ip_num, port, hints, addptr);
    if(status != 0){
        fprintf(stderr, "[Error]: %s\n", gai_strerror(status));
        abort();
    }
}
//make sure to get addptr filled up before calling this func
int _socket(struct addrinfo *addptr){
    const int sockfd = socket(addptr->ai_family, addptr->ai_socktype, addptr->ai_protocol);
    if(sockfd < 0){
        fprintf(stderr, "[ERROR]: Could not create socket -> %s\n", strerror(errno));
        abort();
    }
    return sockfd;
}
void _bind(int socket, struct addrinfo *addptr){
    const int status = bind(socket, addptr->ai_addr, addptr->ai_addrlen);
    if(status != 0){
        fprintf(stderr, "[ERROR]: Could not bind the socket -> %s\n", strerror(errno));
        abort();
    }
}
void _listen(int socket, int backlog){
    const int status = listen(socket, backlog);
    if(status != 0){
        fprintf(stderr, "[ERROR]: Could not listen for connections -> %s\n", strerror(errno));
        abort();
    }
}
int _accept(int socket, struct sockaddr *addptr, socklen_t *address_len){
    const int socket_connection = accept(socket, addptr, address_len);
    if(socket_connection < 0){
        fprintf(stderr, "[ERROR]: Could not accept any connections -> %s\n", strerror(errno));
        abort();
    }
    return socket_connection;
}
char *receiving_data(ServerInfo *svInfo) {
    const size_t cap = 1000;
    char *buf = malloc(cap);
    if (!buf) {
        perror("malloc");
        abort();
    }

    ssize_t received = recv(svInfo->sock_con, buf, cap - 1, 0);
    if (received < 0) {
        fprintf(stderr, "Receive error: %s\n", strerror(errno));
        free(buf);
        abort();
    }
    if (received == 0) {
        free(buf);
        return NULL;
    }

    buf[received] = '\0';
    svInfo->total_recv += (size_t)received;
    return buf;
}
void server_loop(ServerInfo *svInfo, const char *http_response){
    while (TRUE) {
        char *data = receiving_data(svInfo);
        if(data == NULL) break;
        printf("%s\n", data);
        fflush(stdout);
        free(data);

        send(svInfo->sock_con, http_response, strlen(http_response), 0);
    }
}

