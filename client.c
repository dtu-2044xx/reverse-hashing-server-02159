#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#include <sys/socket.h>
#include <sys/types.h>

#include <netinet/in.h>
int inet_addr();

int main() {
    
    char *ip = "192.168.101.10";

    // Create a socket
    int network_socket = socket(AF_INET, SOCK_STREAM, 0);

    // Specify an address for the socket
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(9002);
    server_address.sin_addr.s_addr = inet_addr(ip);

    int connection_status = connect(network_socket, (struct sockaddr*) &server_address, sizeof(server_address));
    if (connection_status == -1) printf("Error in making connection.");

    // Receive data from server
    char server_response[256];
    recv(network_socket, &server_response, sizeof(server_response), 0);

    // Print the data
    printf("The server sent: %s\n", server_response);

    // Send message
    strcpy(server_response, "Hello server, i'm client");
    send(network_socket, server_response, sizeof(server_response), 0);

    // Close the socket
    close(network_socket);

    return 0;
}