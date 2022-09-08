#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <sys/socket.h>
#include <sys/types.h>

#include <netinet/in.h>
#include "initialize_network.c"
#include "openssl/sha.h"


 
int main() {

    int server_socket = initialize_network();
    
    //create listener thread
    pthread_t network_listener;
    pthreat_create(&network_listener,NULL,listen(server_socket),NULL);
   
    
    // Close the socket
    close(server_socket);

    return 0;
}