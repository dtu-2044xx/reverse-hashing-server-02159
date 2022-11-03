#include "../messages.h"
#if (EXPERIMENT == 5)
#include "Split_Request_Into_Threads.h"
#define AMOUNT_OF_SOLVER_THREADS 24

pthread_mutex_t answerMutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t answerCond = PTHREAD_COND_INITIALIZER;

extern pthread_mutex_t queue;

void* solveSHA() { // solveCoordinator
    // Takes requests from priority queue and splits it into smaller intervals being solved in parallel.
    // Cancels all these threads when answer is found.
    // Terminates when there are no more requests in the priority queue.

    // Defining pointers for communication between solveCoordinator and created solver-threads.
    uint64_t* answer = (uint64_t*) malloc(sizeof(uint64_t));
    uint8_t* answerNotFound = (uint8_t*) malloc(sizeof(uint8_t));
    // Defining nodes meant to be a sub-request and then saving in array so solveCoordinator has access to all of them
    struct solveNode* pointers[AMOUNT_OF_SOLVER_THREADS];
    for (int i = 0; i < AMOUNT_OF_SOLVER_THREADS; i++) {
        struct solveNode* solveNode = (struct solveNode*) malloc(sizeof(struct solveNode));
        (*solveNode).answer = answer;
        (*solveNode).answerNotFound = answerNotFound;
        pointers[i] = solveNode;
    }
    // Getting a request from priority queue.
    struct node* node = NULL;
    pthread_mutex_lock(&queue);
    getFirstElement(&node);
    pthread_mutex_unlock(&queue);
    // Solving the request if there was one.
    while (node != NULL) {
        pthread_t threads[AMOUNT_OF_SOLVER_THREADS];
        *answerNotFound = 1;
        // Defining the remaining fields of one of the nodes and then creating a thread solving this sub-request.
        // Doing this for all the nodes.
        uint64_t interval = ((*node).end - (*node).start) / AMOUNT_OF_SOLVER_THREADS;
        for (int i = 0; i < AMOUNT_OF_SOLVER_THREADS; i++) {
            memcpy(&(*pointers[i]).hash, &(*node).hash, sizeof((*node).hash));
            (*pointers[i]).start = (*node).start + interval * i;
            (*pointers[i]).end = i == AMOUNT_OF_SOLVER_THREADS - 1 ? (*node).end : (*node).start + interval * (i + 1) - 1;
            if (pthread_create(&threads[i], NULL, bruteforce, (void*) pointers[i]) != 0)
                printf("Creation of pthread failed.\n");
        }
        // Wait if an answer has not been found.
        pthread_mutex_lock(&answerMutex);
        while (*answerNotFound) {
            pthread_cond_wait(&answerCond, &answerMutex);
        }
        pthread_mutex_unlock(&answerMutex);
        // Kill all the threads as the answer has been found.
        for (int i = 0; i < AMOUNT_OF_SOLVER_THREADS; i++) {
            pthread_cancel(threads[i]);
        }
        // Return answer and save for potential later use.
        pthread_mutex_lock(&answerMutex);
        send_response(*answer, (*node).socket);
        pushSolution((*node).hash, *answer);
        pthread_mutex_unlock(&answerMutex);
        // Free old node and get a new one
        free(node);
        pthread_mutex_lock(&queue);
        getFirstElement(&node);
        pthread_mutex_unlock(&queue);
    }
    // Free the memory allocated in the beginning if this function call
    for (int i = 0; i < AMOUNT_OF_SOLVER_THREADS; i++) free(pointers[i]);
    free(answer);
    free(answerNotFound);
}
#endif