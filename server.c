#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <openssl/sha.h>

#include <sys/socket.h>
#include <sys/types.h>

#include <netinet/in.h>

#include <pthread.h>


#include "tcp-connection.h"
#include "bruteforce.h"
#include "event-handler.h"


int main() {
   printf("starting... \n");
    
    //create listener thread
    pthread_t network_listener;
    pthread_t event_handler;
    
    printf("starting... \n");
    
    pthread_create(&network_listener,NULL,listen1,(void * ) &network_listener);
    pthread_create(&event_handler,NULL,event_handle,(void * ) &event_handler);
    
    printf("starting... \n");
    
    pthread_join(network_listener,NULL);
    printf("starting... \n");
    
    return 0;
}
