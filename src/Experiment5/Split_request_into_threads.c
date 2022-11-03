#include "Split_Request_Into_Threads.h"
#define AMOUNT_OF_SOLVER_THREADS 25 // !!! remember to maybe change this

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

        for (int i = 0; i < AMOUNT_OF_SOLVER_THREADS; i++) {// double check this is a valid distribution!!!
            
            memcpy(&(*pointers[i]).hash, &(*node).hash, sizeof((*node).hash));
            (*pointers[i]).start = (*node).start + interval * i;
            (*pointers[i]).end = i == AMOUNT_OF_SOLVER_THREADS - 1 ? (*node).end : (*node).start + interval * (i + 1) - 1;
            
            #if(TEST)
                printf("%p, %p, Creating solver thread, start: %lu, end: %lu, interval: %lu\n", solveNode, &solveNode, (*solveNode).start, (*solveNode).end, (*solveNode).end - (*solveNode).start);
            #endif
            if (pthread_create(&threads[i], NULL, solveSubRequest, (void*) pointers[i]) != 0)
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
    printf("solveCoordinator/solveSHA terminating.\n");
}
void* solveSubRequest(void* argument) { // based upon the old bruteforce function
    // !!! maybe put this in bruteforce, and just change what happens when result if found and add the wait (1) (use #if for both)
    struct solveNode* node = argument;
    for (uint64_t answer = node->start; answer<=node->end; answer++) {

        // Convert the number in start to an unsigned char array for the SHA256 method.
        unsigned char valueToHash[sizeof(answer)];
        memcpy(valueToHash, &answer, sizeof(answer));

        // Hash the value.
        uint8_t hash[SHA256_DIGEST_LENGTH];
        SHA256(valueToHash, sizeof(valueToHash), hash);

        // Compare the resulting hash with the received one. Break loop iff they are equal.
        int comparisonRes = memcmp(hash, node->hash, SHA256_DIGEST_LENGTH);
        if (comparisonRes == 0) {
            #if(TEST)
                printf("I found the answer.\n");
            #endif
            pthread_mutex_lock(&answerMutex);
            *(*node).answer = answer;
            *(*node).answerNotFound = 0;
            pthread_mutex_unlock(&answerMutex);
            #if(TEST)
                printf("Sending signal.\n");
            #endif
            pthread_cond_signal(&answerCond);
        };
    }
    #if(TEST)
        printf("Waiting to be cancelled.\n");
    #endif
    while (1) {
        sleep(30);
    }
}
