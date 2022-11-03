#include <pthread.h>
#include "event-handler.h"
#include "tcp-connection.h"
#include "solve.h"
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
   printf("starting... \n");

    // If there's a second parameter, it will be used as the port number. Otherwise 5003 will be used as default.
   int port = (argc != 2) ? 5003 : atoi(argv[1]);
    
    //create listener thread
    pthread_t network_listener;
    pthread_t event_handler;
    
    printf("starting... \n");
    pthread_create(&network_listener,NULL,listener,(void * ) &port);
    printf("starting... \n");

    pthread_t solve_coordinator_thread;
    printf("Starting solve_coordinator\n");
    pthread_create(&solve_coordinator_thread, NULL, solve_coordinator, NULL);

    pthread_join(network_listener,NULL);
    printf("starting... \n");
    
    return 0;
}
