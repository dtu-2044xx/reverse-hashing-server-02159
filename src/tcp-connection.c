#include "tcp-connection.h"
#include <sys/socket.h>
#include <netinet/in.h>
#include <stdio.h>
#include "event-handler.h"

int inet_addr();

int initialize_network(){
    printf("initializing network connection \n");
    char *ip = "192.168.101.10";

    // Create server socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    // Define the server address
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(5003);
    server_address.sin_addr.s_addr = inet_addr(ip);

    // Bind the socket to our specified IP and port
    bind(server_socket, (struct sockaddr*) &server_address, sizeof(server_address));
    printf("Connection establised \n");
    return server_socket;
}
int client_socket;
<<<<<<< Updated upstream
void *listen1(void *vargp){
    printf("Starting listener \n");
    int server_socket = initialize_network();
    //main program loop
     printf("waiting for input \n");
=======
//Thead for listening for incomming signals and processing.
void *listener(void* port){
    printf("Starting listener \n");
    int server_socket = initialize_network(port);
    //main networking loop
    printf("Waiting for input\n");
>>>>>>> Stashed changes
    while (1){
       
        listen(server_socket, 1);

        client_socket = accept(server_socket, NULL, NULL);

        // Receive data from client
        char recvMsg[PACKET_REQUEST_SIZE];
        recv(client_socket, &recvMsg, PACKET_REQUEST_SIZE, 0);
<<<<<<< Updated upstream
        printf("Package revieced \n");
=======
        #if(TEST)
            printf("Package revieced \n");
        #endif
        struct request_parameters req;
   
        req= parse_request(recvMsg);
               struct lookupResult result;
    // Look for previous found solution
    result=lookup(req.hash);
    if (result.exists){
        #if (TEST)
            printf("found one in table! \n");
        #endif
        return_to_network(result.value,client_socket);
    // if solution wasn't found, deliver information to SHA-Thread
    } else{
>>>>>>> Stashed changes
        gotMessage(recvMsg,client_socket);

       
    }
    return NULL;
}

//Method to return answer to correct socket
void send_response(uint64_t answer, int client_socket1) {
    printf("send a package \n");
    uint64_t msg = htobe64(answer);
    send(client_socket1, &msg, sizeof(msg),0);
}
