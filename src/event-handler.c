#include <pthread.h>

#include "event-handler.h"
#include "bruteforce.h"
#include "priority-queue.h"
#include "parse-request.h"
#include "tcp-connection.h"
#include "messages.h"
#include "solutions.h"
#include "threadpool.h"
#include "fifo-queue.h"

#define THREAD_POOL_SIZE_BIG 12
#define THREAD_POOL_SIZE_MED 8

int test_amount_package=0;
char * MESSAGE;
int incomming_socket;
pthread_mutex_t message_revieved_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t message_recieved_cond = PTHREAD_COND_INITIALIZER;
int message_initialized =0;

pthread_mutex_t event_mutex;

pthread_cond_t busy_cond;// Shared by event and all threadpools.

// Big thread pool:
thread_pool_t test_pool;
fifo_q test_queue;
pthread_mutex_t work_queue_mutex;
pthread_mutex_t req_answer_mutex;
pthread_cond_t queue_cond;

// Medium thread pool:
thread_pool_t test_pool_2;
fifo_q test_queue_2;
pthread_mutex_t work_queue_mutex_2;
pthread_mutex_t req_answer_mutex_2;
pthread_cond_t queue_cond_2;


int return_to_network(uint64_t answer,int socket) {
    send_response(answer, socket);
}
 
void* request_distributor(){
    struct node *node = NULL;    
    getFirstElement(&node);
    if (node == NULL) printf("[event] Node is NULL.\n");
    #if (TEST)
        printf("Big pool status = %d\nMed pool statuts = %d\n", *test_pool.is_busy, *test_pool_2.is_busy);
    #endif
    while (node != NULL) {
        if (!*test_pool.is_busy) {
            pthread_mutex_lock(test_pool.work_queue_mutex);
            uint64_t interval = (node->end-node->start)/THREAD_POOL_SIZE_BIG;
            for (int i=0; i<THREAD_POOL_SIZE_BIG; i++) {
                uint64_t start = node->start + interval * i;
                uint64_t end = i == THREAD_POOL_SIZE_BIG-1 ? node->end : node->start + interval * (i+1) - 1;
                if (test_queue.len == 0) *test_pool.is_busy = 1;
                test_queue.push(&test_queue,*node,start,end);
                #if (TEST)
                    printf("Big pool got pushed, len = %d\n", test_queue.len);
                #endif
            }
            pthread_mutex_unlock(test_pool.work_queue_mutex);
            pthread_cond_signal(test_pool.queue_cond);
            free(node);
            node = NULL;
        } else if (!*test_pool_2.is_busy) {
            pthread_mutex_lock(test_pool_2.work_queue_mutex);
            uint64_t interval = (node->end-node->start)/THREAD_POOL_SIZE_MED;
            for (int i=0; i<THREAD_POOL_SIZE_MED; i++) {
                uint64_t start = node->start + interval * i;
                uint64_t end = i == THREAD_POOL_SIZE_MED-1 ? node->end : node->start + interval * (i+1) - 1;
                if (test_queue_2.len == 0) *test_pool_2.is_busy = 1;
                test_queue_2.push(&test_queue_2,*node,start,end);
                #if (TEST)
                    printf("Med pool got pushed, len = %d\n", test_queue_2.len);
                #endif
            }
            pthread_mutex_unlock(test_pool_2.work_queue_mutex);
            pthread_cond_signal(test_pool_2.queue_cond);
            free(node);
            node = NULL;
        } else {
            pthread_mutex_lock(&event_mutex);
            pthread_cond_wait(&busy_cond, &event_mutex);
            pthread_mutex_unlock(&event_mutex);
        }
    }
}
   
void *event_handle(void * ptr){
    pthread_mutex_init(&event_mutex,NULL);

    pthread_cond_init(&busy_cond,NULL);// Shared by event and all threadpools.
    test_pool_2.busy_cond = &busy_cond;
    test_pool.busy_cond = &busy_cond;

    // Big thread pool:
    test_queue.push = push;
    test_queue.pop = pop;
    test_queue.len = 0;
    test_queue.head = NULL;
    test_queue.tail = NULL;
    pthread_mutex_init(&work_queue_mutex,NULL);
    pthread_mutex_init(&req_answer_mutex,NULL);
    pthread_cond_init(&queue_cond,NULL);
    test_pool.thread_amount = THREAD_POOL_SIZE_BIG;
    test_pool.is_busy = malloc(sizeof(uint8_t));
    *test_pool.is_busy = 0;
    test_pool.work_queue = &test_queue;
    test_pool.work_queue_mutex = &work_queue_mutex;
    test_pool.req_answer_mutex = &req_answer_mutex;
    test_pool.queue_cond = &queue_cond;
    test_pool.create_threads = create_threads;
    test_pool.create_threads(&test_pool);

    // Medium thread pool:
    test_queue_2.push = push;
    test_queue_2.pop = pop;
    test_queue_2.len = 0;
    test_queue_2.head = NULL;
    test_queue_2.tail = NULL;
    pthread_mutex_init(&work_queue_mutex_2,NULL);
    pthread_mutex_init(&req_answer_mutex_2,NULL);
    pthread_cond_init(&queue_cond_2,NULL);
    test_pool_2.thread_amount = THREAD_POOL_SIZE_MED;
    test_pool_2.is_busy = malloc(sizeof(uint8_t));
    *test_pool_2.is_busy = 0;
    test_pool_2.work_queue = &test_queue_2;
    test_pool_2.work_queue_mutex = &work_queue_mutex_2;
    test_pool_2.req_answer_mutex = &req_answer_mutex_2;
    test_pool_2.queue_cond = &queue_cond_2;
    test_pool_2.create_threads = create_threads;
    test_pool_2.create_threads(&test_pool_2);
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
    request_distributor();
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
