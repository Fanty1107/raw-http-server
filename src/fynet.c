#include "fynet.h"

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

