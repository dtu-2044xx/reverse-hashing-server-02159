#include <pthread.h>

#include "event-handler.h"
#include "bruteforce.h"
#include "priority-queue.h"
#include "parse-request.h"
#include "tcp-connection.h"
#include "messages.h"
#include "solutions.h"
#include <semaphore.h>


//Ararys for multithreading
int solution_found;
sem_t[MAXTHREADS] flags; 
struct node[MAXTHREADS] node_array;

int test_amount_package=0;
pthread_mutex_t message_revieved_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t message_recieved_cond = PTHREAD_COND_INITIALIZER;
int message_initialized =0;

int return_to_network(uint64_t answer,int socket) {
    send_response(answer, socket);
}
 
void* solveSHA(){
    struct node *node = (struct node*) malloc(sizeof(struct node));    
    getFirstElement(&node);

    if (node == NULL) printf("Node is NULL.\n");
    else {
        solution_found=1;
        //Split task in smaller bits
        uint64_t range = node->end - node->start;
        uint64_t current=0;
        while(solution_found){
            for (int i =0; i<MAXTHREADS;i++ ){
                int flag_value;
                sem_getvalue(flag[i],&flag_value);
                if (flag_value==0){
                    node_array[i]=*node;
                    node_array[i].start=node->start+current;
                    node_array[i].end=node->start+current+SEARCH_INTERVAL;
                    current=current+SEARCH_INTERVAL;
                    if (current>=range){
                        node_array[i].end=node->end;
                        
                        break;
                    }
                    
                    sem_post(flag[i]);
                }
            }
        }


        //bruteforce( node);
        
    }
}
void initialize_threads() {
    for (int i =0; i<MAXTHREADS; i++){
        sem_init(flag[i],0,0);
    }

}  
void brutethread(int i){
    while(1){
       sem_wait(flag[i]);
       struct node* pointer= &node_array[i];
       if (bruteforce(pointer)){
          solution_found=0;
       }
       sem_post(flag[i]);
        
    }
}

void *event_handle(void * ptr){
    initialize_threads();
    
    
    
    while(1){
    
        pthread_mutex_lock(&message_revieved_lock);
        while(message_initialized==0){
            pthread_cond_wait(&message_recieved_cond,&message_revieved_lock);
        }
    
        
        network_package_recieved1();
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
    insert(newNode, socket);
    
    message_initialized=1;

    pthread_cond_signal(&message_recieved_cond);
        
    pthread_mutex_unlock(&message_revieved_lock);
    
}

int network_package_recieved1() {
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
