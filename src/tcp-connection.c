#include "tcp-connection.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include "event-handler.h"
#include "messages.h"
#include "solutions.h"
#include "parse-request.h"
#include <semaphore.h>

sem_t tcpflag;
int inet_addr();

int initialize_network(void* port){
    sem_init(&tcpflag,0,0);
    sem_post(&tcpflag);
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
void *listener(void* port){
    printf("Starting listener \n");
    int server_socket = initialize_network(port);
    //main program loop
    printf("Waiting for input\n");
    while (1){
       
        listen(server_socket, 1);

        client_socket = accept(server_socket, NULL, NULL);

        // Receive data from client
        char recvMsg[PACKET_REQUEST_SIZE];
        recv(client_socket, &recvMsg, PACKET_REQUEST_SIZE, 0);
        #if(TEST)
            printf("Package revieced \n");
        #endif
        struct node req;
   
        req= parse_request(recvMsg);
               struct lookupResult result;
    result=lookup(req.hash);
    if (result.exists){
        #if (TEST)
            printf("found one in table! \n");
        #endif
        send_response(result.value,client_socket);
    } else{
        gotMessage(recvMsg,client_socket);
    }
       
    }
    return NULL;
}

void send_response(uint64_t answer, int client_socket1) {
    //sem_wait(&tcpflag);
    #if(TEST)
        printf("send a package \n");
    #endif
    uint64_t msg = htobe64(answer);
    send(client_socket1, &msg, sizeof(msg),0);
    //sem_post(&tcpflag);
}

