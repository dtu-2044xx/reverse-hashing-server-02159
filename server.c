#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <openssl/sha.h>

#include <sys/socket.h>
#include <sys/types.h>

#include <netinet/in.h>

#include <pthread.h>

#include "event-handler.h"
#include "tcp-connection.h"
#include "bruteforce.h"

int main() {
   printf("starting... \n");
    
    //create listener thread
    pthread_t network_listener;
    printf("starting... \n");
    
    pthread_create(&network_listener,NULL,listen1,NULL);
    printf("starting... \n");
    
    while(1){
        
    }
    pthread_join(network_listener,NULL);
    printf("starting... \n");
    
    return 0;
}