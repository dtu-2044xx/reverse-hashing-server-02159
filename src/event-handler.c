#include <pthread.h>
#include <stdio.h>
#include "event-handler.h"
#include "bruteforce.h"
#include "priority-queue.h"
#include "parse-request.h"
#include "tcp-connection.h"
#include "messages.h"
#include "solutions.h"
#include "Sha_multithreaded_small_packets.h"

/* Event_handler is used for internal communication of the server
   
*/

struct lookupResult result;
int index_sha;

sem_t queue;

int test_amount_package=0;
pthread_mutex_t message_revieved_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t message_recieved_cond = PTHREAD_COND_INITIALIZER;
int message_initialized =0;

int inet_addr(ip); 
/*
    First layer of solving SHA
    Looks for previous solutions
    Sends to chosen SHA-solver
*/
void solveSHA(){
    #if(TEST)
        printf("            entering solveSHA \n");
    #endif
    struct node *node = (struct node*) malloc(sizeof(struct node));    
    //locking queue
    sem_wait(&queue);
    getFirstElement(&node);
    //unlocking queue
    
    while(listIsEmpty!=2){
        sem_post(&queue);
      
        //getFirstElement(&node);
        if (node == NULL){
             printf("Node is NULL.\n");
        } else {
            #if(TEST)
                printf("            Node not null,checking list and breaking into pieces \n");
                uint64_t range=(node->end)-(node->start);
                printf("range: %ld \n",range); 
            #endif
            result=lookup(node->hash);
            if (result.exists){
                #if (TEST)
                    printf("found one in table! \n");
                #endif
                send_response(result.value,node->socket);
            } else{
                #if (EXPERIMENT==0)
                    bruteforce( node);        
                #endif
                #if (EXPERIMENT==1)
                    solveSHAMultithreadedSmallPackets(node);        
                #endif
                
            }
        }

        sem_wait(&queue);
        getFirstElement(&node);
        //unlocking queue
    }
    sem_post(&queue);
    //free(node);
}

void *event_handle(void * ptr){
    #if (EXPERIMENT==1)
        //initialize threads for Sha_multithreaded_small_packets
        initialize_threads();        
    #endif
    while(1){
    
        pthread_mutex_lock(&message_revieved_lock);
        while(message_initialized==0){
            pthread_cond_wait(&message_recieved_cond,&message_revieved_lock);
        }
        pthread_mutex_unlock(&message_revieved_lock);
        
        
        solveSHA();
        #if(TEST)
        printf("Done queueing: %d \n",test_amount_package);
        #endif
        #if(TEST)
            printf("unlocked \n");
            printf("returning to wait state \n");
        #endif
        message_initialized=0;
        
    }
}

int gotMessage(char message[PACKET_REQUEST_SIZE], int socket){
    
    pthread_mutex_lock(&message_revieved_lock);
   
    socket;
    struct node *newNode = (struct node*) malloc(sizeof(struct node));
    *newNode = parse_request(message);
    // make sure everything works if there are multiple things in the priority queue
    #if(TEST)
        printf("queueing \n");
    #endif
    
    //Locking queue to work on it
    sem_wait(&queue);
    insert(newNode, socket);
    //unlocking queue
    sem_post(&queue);
    message_initialized=1;

    pthread_cond_signal(&message_recieved_cond);
        
    pthread_mutex_unlock(&message_revieved_lock);
    
}
