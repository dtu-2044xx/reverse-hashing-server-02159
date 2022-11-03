#include "solve.h"
// 2 is the correct answer, 3 is the computed answer

#define AMOUNT_OF_SOLVER_THREADS 25

pthread_mutex_t answerMutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t answerCond = PTHREAD_COND_INITIALIZER;

extern pthread_mutex_t priorityQueueMutex;
extern pthread_cond_t requestReceivedCond;
extern short isSolveCoordinatorWaiting;

void* solve_coordinator() {
    uint64_t* answer = (uint64_t*) malloc(sizeof(uint64_t));
    struct solveNode* pointers[AMOUNT_OF_SOLVER_THREADS];
    while (1) {
        struct node *node = NULL;
        pthread_mutex_lock(&priorityQueueMutex);
        getFirstElement(&node);
        
        if (node == NULL) {
            #if(TEST)
                printf("Nothing to solve.\n");
            #endif
            isSolveCoordinatorWaiting = 1;
            pthread_mutex_unlock(&priorityQueueMutex);
            pthread_cond_wait(&requestReceivedCond, &priorityQueueMutex);
            pthread_mutex_unlock(&priorityQueueMutex);
            isSolveCoordinatorWaiting = 0;
            continue;
        }
        pthread_mutex_unlock(&priorityQueueMutex);
        pthread_t threads[AMOUNT_OF_SOLVER_THREADS];
        #if(TEST)
            printf("Request to solve: start: %lu, end: %lu\n", (*node).start, (*node).end);
        #endif
        uint64_t interval = ((*node).end - (*node).start) / AMOUNT_OF_SOLVER_THREADS;

        for (int i = 0; i < AMOUNT_OF_SOLVER_THREADS; i++) {// double check this is a valid distribution!!!
            struct solveNode* solveNode = (struct solveNode*) malloc(sizeof(struct solveNode));
            pointers[i] = solveNode;
            memcpy(&(*solveNode).hash, &(*node).hash, sizeof((*node).hash));
            (*solveNode).start = (*node).start + interval * i;
            (*solveNode).end = i == AMOUNT_OF_SOLVER_THREADS - 1 ? (*node).end : (*node).start + interval * (i + 1) - 1;
            (*solveNode).answer = answer;
            #if(TEST)
                printf("%p, %p, Creating solver thread, start: %lu, end: %lu, interval: %lu\n", solveNode, &solveNode, (*solveNode).start, (*solveNode).end, (*solveNode).end - (*solveNode).start);
            #endif
            if (pthread_create(&threads[i], NULL, solveSubRequest, (void*) solveNode) != 0)
                printf("Creation of pthread failed.\n");
        }
        #if(TEST)
            for (int i = 0; i < AMOUNT_OF_SOLVER_THREADS; i++) {
                printf("threads: %u: %lu\n", i, threads[i]);
            }
            printf("I should wait here.\n");
        #endif
        pthread_cond_wait(&answerCond, &answerMutex); // take care of spurious wake-ups somehow?
        pthread_mutex_unlock(&answerMutex);
        #if(TEST)
            printf("Answer has been found.\n");
        #endif
        for (int i = 0; i < AMOUNT_OF_SOLVER_THREADS; i++) {
            #if(TEST)
                printf("this thread: %lu\n", threads[i]);
            #endif
            pthread_cancel(threads[i]);
            #if(TEST)
                printf("Cancelled thread. Now freeing solveNode\n");
            #endif
            free(pointers[i]);
            #if(TEST)
                printf("done freeeing\n");
            #endif
        }
        #if(TEST)
            printf("Saving solution for potential later use.\n");
        #endif//maybe save answer and use in both, maybe use the answer mutex?
        pushSolution((*node).hash, *answer);
        #if(TEST)
            printf("Returning answer\n");
        #endif
        pthread_mutex_lock(&answerMutex);
        return_to_network(*answer, (*node).socket);
        pthread_mutex_unlock(&answerMutex);
        free(node); // the fields of the structure can still be accessed after this, so is this done correctly?
    }
}
void* solveSubRequest(void* argument) { // based upon the old bruteforce function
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
            pthread_mutex_unlock(&answerMutex);
            while (1) { // can probably optimize (problem to solve here is if the result is found before solve_coordinator starts waiting for the signal)
                #if(TEST)
                    printf("Sending signal.\n");
                #endif
                pthread_cond_signal(&answerCond);
                sleep(0.1);
            }
        };
    }
    #if(TEST)
        printf("Waiting to be cancelled.\n");
    #endif
    while (1) {
        sleep(30);
    }
}
