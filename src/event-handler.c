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
#include "Sha_multithreaded_small_packets_no_busy.h"

/* Event_handler is used for internal communication of the server
   
*/

struct lookupResult result;
int index_sha;

pthread_mutex_t queue= PTHREAD_MUTEX_INITIALIZER;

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
    pthread_mutex_lock(&queue);
    getFirstElement(&node);
    //unlocking queue
    
    while(listIsEmpty!=2){
        pthread_mutex_unlock(&queue);
      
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
                    bruteforce(node);        
                #endif
                #if (EXPERIMENT==1)
                    solveSHAMultithreadedSmallPackets(node);        
                #endif
                
            }
        }

        pthread_mutex_lock(&queue);
        getFirstElement(&node);
        //unlocking queue
    }
    pthread_mutex_unlock(&queue);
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
   
    socket;
    struct node *newNode = (struct node*) malloc(sizeof(struct node));
    *newNode = parse_request(message);
    // make sure everything works if there are multiple things in the priority queue
    #if(TEST)
        printf("queueing \n");
    #endif
    
    //Locking queue to work on it
    pthread_mutex_lock(&queue);
    insert(newNode, socket);
    //unlocking queue
    pthread_mutex_unlock(&queue);
            
    message_initialized=1;
    //printf("Done queueing: %d \n",test_amount_package);
       
    pthread_cond_signal(&message_recieved_cond);
        
    pthread_mutex_unlock(&message_revieved_lock);
    
}
