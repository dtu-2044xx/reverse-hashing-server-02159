#include "../messages.h"
#if (EXPERIMENT == 5)
#include "Split_Request_Into_Threads.h"
#define AMOUNT_OF_SOLVER_THREADS 24 // !!! remember to maybe change this

pthread_mutex_t answerMutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t answerCond = PTHREAD_COND_INITIALIZER;

extern pthread_mutex_t queue;

void* solveSHA() { // solveCoordinator
    // Takes requests from priority queue and splits it into smaller intervals being solved in parallel.
    // Cancels all these threads when answer is found.
    // Terminates when there are no more requests in the priority queue. 
    uint64_t* answer = (uint64_t*) malloc(sizeof(uint64_t));
    uint8_t* answerNotFound = (uint8_t*) malloc(sizeof(uint8_t));
    struct solveNode* pointers[AMOUNT_OF_SOLVER_THREADS];
    for (int i = 0; i < AMOUNT_OF_SOLVER_THREADS; i++) {
        struct solveNode* solveNode = (struct solveNode*) malloc(sizeof(struct solveNode));
        (*solveNode).answer = answer;
        (*solveNode).answerNotFound = answerNotFound;
        pointers[i] = solveNode;
    }

    struct node* node = NULL;
    pthread_mutex_lock(&queue);
    getFirstElement(&node);
    pthread_mutex_unlock(&queue);
    while (node != NULL) {
        pthread_t threads[AMOUNT_OF_SOLVER_THREADS];
        *answerNotFound = 1;
        #if(TEST)
            printf("Request to solve: start: %lu, end: %lu\n", (*node).start, (*node).end);
        #endif
        uint64_t interval = ((*node).end - (*node).start) / AMOUNT_OF_SOLVER_THREADS;

        for (int i = 0; i < AMOUNT_OF_SOLVER_THREADS; i++) {
            
            memcpy(&(*pointers[i]).hash, &(*node).hash, sizeof((*node).hash));
            (*pointers[i]).start = (*node).start + interval * i;
            (*pointers[i]).end = i == AMOUNT_OF_SOLVER_THREADS - 1 ? (*node).end : (*node).start + interval * (i + 1) - 1;
            
            #if(TEST)
                printf("%p, %p, Creating solver thread, start: %lu, end: %lu, interval: %lu\n", solveNode, &solveNode, (*solveNode).start, (*solveNode).end, (*solveNode).end - (*solveNode).start);
            #endif
            if (pthread_create(&threads[i], NULL, bruteforce, (void*) pointers[i]) != 0)
                printf("Creation of pthread failed.\n");
        }
        pthread_mutex_lock(&answerMutex);
        while (*answerNotFound) {
            #if(TEST)
                printf("I should wait here.\n");
            #endif
            pthread_cond_wait(&answerCond, &answerMutex);
        }
        pthread_mutex_unlock(&answerMutex);
        #if(TEST)
            printf("Answer has been found. Now cancelling threads.\n");
        #endif
        for (int i = 0; i < AMOUNT_OF_SOLVER_THREADS; i++) {
            pthread_cancel(threads[i]);
        }
        #if(TEST)
            printf("Returning answer and pushing it to solutions for pontential later use.\n");
        #endif
        pthread_mutex_lock(&answerMutex);
        send_response(*answer, (*node).socket);
        pushSolution((*node).hash, *answer);
        pthread_mutex_unlock(&answerMutex);
        free(node);
        #if(TEST)
            printf("Getting new node from priority queue.\n");
        #endif
        pthread_mutex_lock(&queue);
        getFirstElement(&node);
        pthread_mutex_unlock(&queue);
    }
    for (int i = 0; i < AMOUNT_OF_SOLVER_THREADS; i++) free(pointers[i]);
    free(answer);
    free(answerNotFound);
    printf("solveSHA (solveCoordinator) terminating.\n");
}
#endif