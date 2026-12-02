#ifndef FYNET_H
#define FYNET_H
#define _POSIX_C_SOURCE 200112L

#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <errno.h>
#include <unistd.h>

#define BUF_SIZE 1000

#define HOST "localhost"
#define PORT "6767"

#define TRUE 1
#define FALSE 0

typedef struct{
    int sock_con;
    size_t total_recv;
    struct addrinfo *add_info;
}ServerInfo;

ServerInfo fill_server_info(int socket_con, struct addrinfo *add_info);
void _getaddrinfo(const char *ip_num, const char *port, struct addrinfo *hints, struct addrinfo **addptr);
int _socket(struct addrinfo *addptr);
void _bind(int socket, struct addrinfo *addptr);
void _listen(int socket, int backlog);
int _accept(int socket, struct sockaddr *addptr, socklen_t *address_len);
char *receiving_data(ServerInfo *svInfo);
void server_loop(ServerInfo *svInfo, const char *http_response);


#endif//FYNET_H
