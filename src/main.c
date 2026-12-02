#include "fynet.h"

char buf[BUF_SIZE];
//TODO: read a html file and parse into the body of a http_reponse, and make buf dinamic
int main(){
    const char *http_response =
    "HTTP/1.1 200 OK\r\n"
    "Content-Type: text/html\r\n"
    "Content-Length: 28\r\n"
    "Connection: keep-alive\r\n"
    "\r\n"
    "<h1>close</h1>\r\n"
    "<h3>teste</h3>\n";
/*
    const char *http_request =
    "GET /index.html HTTP/1.1\r\n"
    "Host: localhost:6767\r\n"
    "User-Agent: Mozilla/5.0 (Windows NT 5.0; rv:1.1)\r\n"
    "Accept: text/html\r\n"
    "Accept-Language: en-US, en; q=0.5\r\n"
    "Accept-Encoding: gzip, deflate\n";
*/
    struct addrinfo hints;
    memset(&hints, 0, sizeof(hints));
    hints.ai_family   = AF_INET;     /* IPv4 */
    hints.ai_socktype = SOCK_STREAM; /* TCP */
    hints.ai_flags = AI_PASSIVE;

    struct addrinfo* server_info;
    _getaddrinfo("localhost", "6767", &hints, &server_info);
    const int sockfd = _socket(server_info);
    _bind(sockfd, server_info);
    _listen(sockfd, 10);
    const int socket_connec = _accept(sockfd, NULL, NULL);
    size_t total_received = 0;
    send(socket_connec, http_response, strlen(http_response) - 1, MSG_EOR);
    //send(socket_connec, http_request, strlen(http_request), MSG_EOR);
    for(;;){
    if (total_received >= sizeof(buf) - 1) {
        break;
    }
    const ssize_t received = recv(
        socket_connec,
        buf + total_received,
        sizeof(buf) - 1 - total_received,
        0
    );
    if (received < 0) {
        fprintf(stderr, "Receive error: %s\n", strerror(errno));
        abort();
    }
    total_received += (size_t)received;
    printf("Content: %s", buf);
    }
    buf[total_received] = '\0';
   // printf("Content: %s", buf);

    freeaddrinfo(server_info);
    close(sockfd);
    close(socket_connec);
    return 0;
}
