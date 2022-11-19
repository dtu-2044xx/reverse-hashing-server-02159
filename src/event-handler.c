#include <stdio.h>
#include "event-handler.h"
#include "parse-request.h"
#include "solutions.h"
#include <pthread.h>
#if (EXPERIMENT==0 || EXPERIMENT==8)
    #include "Milestone/Sha_milestone.h"
#endif
#if (EXPERIMENT==1)
    #include "Experiment1/Sha_multithreaded_small_packets.h"
#endif
#if (EXPERIMENT==2)
    #include "Experiment2/Sha_multithreaded_small_packets_no_busy.h"
#endif
#if (EXPERIMENT==3)
    #include "Experiment3/Sha_multithreaded_small_packets_no_busy_experiment3.h"
#endif
#if (EXPERIMENT == 4 || EXPERIMENT == 6)
    #include "Experiment4/Multiple_thread_pools_experiment_4.h"
#endif
#if (EXPERIMENT == 5 || EXPERIMENT == 7)
    #include "Experiment5/Split_request_into_threads.h"
#endif
#if (EXPERIMENT == 8)
    #include "Experiment8/hash-table.h"
#endif
#if (EXPERIMENT == 99)
    #include "Final/final.h"
#endif

int index_sha;
pthread_mutex_t queue= PTHREAD_MUTEX_INITIALIZER;
int test_amount_package=0;
pthread_mutex_t message_revieved_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t message_recieved_cond = PTHREAD_COND_INITIALIZER;
int message_initialized =0;
/*
    First layer of solving SHA
    Looks for previous solutions
    Sends to chosen SHA-solver
*/
void *event_handle(void * ptr){
    #if (EXPERIMENT==1)
        //initialize threads for Sha_multithreaded_small_packets
        initialize_threads();        
    #endif
    #if (EXPERIMENT==2)
        //initialize threads for Sha_multithreaded_small_packets
        initialize_threads();        
    #endif    
    #if (EXPERIMENT == 3 || EXPERIMENT == 99)
        //initialize threads for Sha_multithreaded_small_packets
        initialize_threads();        
    #endif
    #if (EXPERIMENT == 4 || EXPERIMENT == 6)
        initialize_thread_pools();
    #endif
    while(1){
        // waiting for network messages
        pthread_mutex_lock(&message_revieved_lock);
        while(message_initialized==0){
            pthread_cond_wait(&message_recieved_cond,&message_revieved_lock);
        }
        pthread_mutex_unlock(&message_revieved_lock);

        // Call experiment and solve
        #if (EXPERIMENT == 4 || EXPERIMENT == 6)
        if (listIsEmpty!=2) solveSHA();
        #else
        solveSHA();
        #endif

        #if(TEST)
            printf("unlocked \n");
            printf("returning to wait state \n");
        #endif
        message_initialized=0;
    }
}
/* Package recieved from network
   Package will be put in queue
   Main thread will be informed 
*/
int gotMessage(char message[PACKET_REQUEST_SIZE], int socket){
    //locking 
    pthread_mutex_lock(&message_revieved_lock);
    //Create a node
    struct node *newNode = (struct node*) malloc(sizeof(struct node)); 
    *newNode = parse_request(message);
    #if(TEST)
        printf("queueing \n");
    #endif
        //Locking queue to work on it
    pthread_mutex_lock(&queue);
    insert(newNode, socket);
    //unlocking queue
    pthread_mutex_unlock(&queue);

    //set signal to wake event-handler        
    message_initialized=1;
    pthread_cond_signal(&message_recieved_cond);
    pthread_mutex_unlock(&message_revieved_lock);
}
