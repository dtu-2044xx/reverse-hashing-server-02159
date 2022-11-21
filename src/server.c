#include <pthread.h>
#include "event-handler.h"
#include "tcp-connection.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
   printf("starting... \n");

    // If there's a second parameter, it will be used as the port number. Otherwise 5003 will be used as default.
   int port = (argc != 2) ? 5003 : atoi(argv[1]);
    

    pthread_t network_listener; // Thread for listening to the client
    pthread_t event_handler;    // Thread for our event-handler
    
    printf("starting... \n");
    pthread_create(&network_listener,NULL,listener,(void * ) &port);
    pthread_create(&event_handler,NULL,event_handle,(void * ) &event_handler);
    printf("starting... \n");
    
    pthread_join(network_listener,NULL);
    printf("starting... \n");
    
    return 0;
}
