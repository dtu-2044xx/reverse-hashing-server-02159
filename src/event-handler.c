#include <pthread.h>

#include "event-handler.h"
#include "bruteforce.h"
#include "priority-queue.h"
#include "parse-request.h"
#include "tcp-connection.h"
#include "messages.h"
#include "solutions.h"

uint64_t bruteforce();
int test_amount_package=0;
char * MESSAGE;
int incomming_socket;
pthread_mutex_t message_revieved_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t message_recieved_cond = PTHREAD_COND_INITIALIZER;
int message_initialized =0;

int return_to_network(uint64_t answer,int socket) {
    send_response(answer, socket);
}
 
void* solveSHA(){
    struct node *node = NULL;    
    getFirstElement(&node);

    if (node == NULL) printf("Node is NULL.\n");
    else {
        uint64_t answer = bruteforce((*node).hash, (*node).start, (*node).end);
        pushSolution((*node).hash, answer);
        int socket=(*node).socket;
        free(node); // the fields of the structure can still be accessed after this, so is this done correctly?

        return_to_network(answer,socket);
    }
}
   
void *event_handle(void * ptr){
    while(1){
    
        pthread_mutex_lock(&message_revieved_lock);
        while(message_initialized==0){
            pthread_cond_wait(&message_recieved_cond,&message_revieved_lock);
        }
    
        
        network_package_recieved1(MESSAGE, incomming_socket);
        message_initialized=0;
        
    }
}

int gotMessage(char message[PACKET_REQUEST_SIZE], int socket){
    
    pthread_mutex_lock(&message_revieved_lock);
   
    MESSAGE=message;
    incomming_socket=socket;

    message_initialized=1;

    pthread_cond_signal(&message_recieved_cond);
        
    pthread_mutex_unlock(&message_revieved_lock);
    
}

int network_package_recieved1(char message[PACKET_REQUEST_SIZE],int socket) {
    struct node *newNode = (struct node*) malloc(sizeof(struct node));
    *newNode = parse_request(message);
    // make sure everything works if there are multiple things in the priority queue
    #if(TEST)
        printf("queueing \n");
    #endif
    insert(newNode, socket);
    // solvesha();
    pthread_t findSha;
    pthread_create(&findSha,NULL,solveSHA,NULL);
   
    #if(TEST)
        printf("Done queueing: %d \n",test_amount_package);
    #endif
    pthread_mutex_unlock(&message_revieved_lock);
    #if(TEST)
        printf("unlocked \n");
        printf("returning to wait state \n");
    #endif
    return 0;
}
