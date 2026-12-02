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

void _getaddrinfo(const char *ip_num, const char *port, struct addrinfo *hints, struct addrinfo **addptr);
int _socket(struct addrinfo *addptr);
void _bind(int socket, struct addrinfo *addptr);
void _listen(int socket, int backlog);
int _accept(int socket, struct sockaddr *addptr, socklen_t *address_len);

#endif//FYNET_H
