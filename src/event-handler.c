#include "event-handler.h"

pthread_mutex_t priorityQueueMutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t requestReceivedCond = PTHREAD_COND_INITIALIZER;
short isSolveCoordinatorWaiting = 0;

int return_to_network(uint64_t answer,int socket) {
    send_response(answer, socket);
}
/* spurious wake-ups

can maybe unlock priorityQueue when a request is received, and then only unlock in the solveCoordinator if node is not NULL?
Signal when a new request is sreceived*/

int gotMessage(char message[PACKET_REQUEST_SIZE], int socket){
    struct node *newNode = (struct node*) malloc(sizeof(struct node));
    *newNode = parse_request(message);
    #if(TEST)
        printf("queueing \n");
    #endif
    pthread_mutex_lock(&priorityQueueMutex);
    insert(newNode, socket);
    pthread_mutex_unlock(&priorityQueueMutex);
    while (isSolveCoordinatorWaiting) {
        pthread_cond_signal(&requestReceivedCond);
        sleep(0.1); // can probably optimize (problem to solve here is if signal is sent before solveCoordinator starts waiting)
    }
}