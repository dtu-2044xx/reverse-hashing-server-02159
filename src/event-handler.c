#include <pthread.h>

#include "event-handler.h"
#include "bruteforce.h"
#include "priority-queue.h"
#include "parse-request.h"
#include "tcp-connection.h"

uint64_t bruteforce();
int test_amount_package=0;
int return_to_network();
int send_response();
char * MESSAGE;
int incomming_socket;
pthread_mutex_t message_revieved_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t message_recieved_cond = PTHREAD_COND_INITIALIZER;
int message_initialized =0;

int return_to_network(uint64_t answer) {
    send_response(answer);
}
 
void *event_handle(void * ptr,int socket){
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
    if (test_amount_package<10){
    
    struct request_parameters req = parse_request(message);
    // make sure everything works if there are multiple things in the priority queue
    printf("queueing \n");
    insert(req.hash, req.start, req.end, req.priority, socket);
    test_amount_package++;
   
    printf("Done queueing: %d \n",test_amount_package);
    } 
    pthread_mutex_unlock(&message_revieved_lock);
    printf("unlocked \n");
    if (test_amount_package==10) {
        for (int j=0 ; j<10;j++){
            struct node *node = NULL;    
            getFirstElement(&node);
    
            if (node == NULL) printf("Node is NULL.\n");
            else {
                uint64_t answer = bruteforce((*node).hash, (*node).start, (*node).end);
    //     // printf("Freeing node.\n");
    //     // printf("node: %p\n", node);
    //     // printf("(*node).start: %lu\n", (*node).start);
                printf("urgency: %lu \n",(*node).urgency);
                socket=(*node).socket;
                free(node);
    //     // printf("Node freed.\n");
    //     // printf("node: %p\n", node);
    //     // printf("(*node).start: %lu\n", (*node).start); // why can this still be accessed? Shouldn't it have been freed?

                return_to_network(answer,socket);
            }
        }
        test_amount_package=0;
    }
    printf("returning to wait state \n");
    return 0;
}
