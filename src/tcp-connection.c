#include "tcp-connection.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include "event-handler.h"

int inet_addr();

int initialize_network(void* port){
    printf("initializing network connection \n");
    char *ip = "192.168.101.10";

    // Create server socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    // Define the server address
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    printf("port:%d\n", *((int *)port));
    server_address.sin_port = htons( *((int *) port) );
    server_address.sin_addr.s_addr = inet_addr(ip);

    // Bind the socket to our specified IP and port
    bind(server_socket, (struct sockaddr*) &server_address, sizeof(server_address));
    printf("Connection establised \n");
    return server_socket;
}
int client_socket;
void *listen1(void* port){
    printf("Starting listener \n");
    int server_socket = initialize_network(port);
    //main program loop
     printf("waiting for input \n");
    while (1){
       
        listen(server_socket, 1);

        client_socket = accept(server_socket, NULL, NULL);

        // Receive data from client
        char recvMsg[PACKET_REQUEST_SIZE];
        recv(client_socket, &recvMsg, PACKET_REQUEST_SIZE, 0);
        printf("Package revieced \n");
        gotMessage(recvMsg,client_socket);

       
    }
    return NULL;
}

void send_response(uint64_t answer, int client_socket1) {
    printf("send a package \n");
    uint64_t msg = htobe64(answer);
    send(client_socket1, &msg, sizeof(msg),0);
}
