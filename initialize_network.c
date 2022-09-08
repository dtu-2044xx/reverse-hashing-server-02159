#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <sys/socket.h>
#include <sys/types.h>

#include <netinet/in.h>

#include "openssl/sha.h"
int initialize_network(){

    
    char *ip = "192.168.101.10";

    // Create server socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);

    // Define the server address
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(9002);
    server_address.sin_addr.s_addr = inet_addr(ip);

    // Bind the socket to our specified IP and port
    bind(server_socket, (struct sockaddr*) &server_address, sizeof(server_address));
    return server_socket;
}
int listen(int server_socket){

    //main program loop
    while (true){
        listen(server_socket, 1);

        int client_socket = accept(server_socket, NULL, NULL);
        // Send message
        char server_message[256] = "You have reached the server";
        //sha256(10,server_message);
        send(client_socket, server_message, sizeof(server_message), 0);

        // Receive data from client
        recv(client_socket, &server_message, sizeof(server_message), 0);

        // Print the data
        printf("The client sent: %s\n", server_message);

    }
}
