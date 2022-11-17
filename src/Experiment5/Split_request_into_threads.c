#include "../messages.h"
#if (EXPERIMENT == 5 || EXPERIMENT == 7)
#include "Split_request_into_threads.h"

#define AMOUNT_OF_SOLVER_THREADS 24

pthread_mutex_t answerMutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t answerCond = PTHREAD_COND_INITIALIZER;

extern pthread_mutex_t queue;

#if (EXPERIMENT == 5)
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

#elif (EXPERIMENT == 7)
pthread_cond_t waitCond = PTHREAD_COND_INITIALIZER;
pthread_cond_t scWaitCond = PTHREAD_COND_INITIALIZER;
void* solveSHA() { // solveCoordinator
    // Takes requests from priority queue and splits it into smaller intervals being solved in parallel.
    // Does not cancel the threads when answer is found. They go to sleep instead, waiting to be woken up.
    // Terminates when there are no more requests in the priority queue.

    printf("[sc] solveCoordinator starting.\n");
    // Defining pointers for communication between solveCoordinator and created solver-threads.
    uint64_t* answer = (uint64_t*) malloc(sizeof(uint64_t));
    uint8_t* answerNotFound = (uint8_t*) malloc(sizeof(uint8_t));
    uint8_t* shouldTerminate = (uint8_t*) malloc(sizeof(uint8_t));
    *shouldTerminate = 0;
    // Defining array of threads, later used to create and join threads.
    pthread_t threads[AMOUNT_OF_SOLVER_THREADS];
    // Defining nodes containing information each thread will need.
    // Saving these in an array so solveCoordinator has access to all of them.
    // One node is passed to each solver-thread.
    struct solveNode* pointers[AMOUNT_OF_SOLVER_THREADS];
    for (int i = 0; i < AMOUNT_OF_SOLVER_THREADS; i++) {
        // Defining those fields of the nodes that are pointers, since they do not change.
        struct solveNode* solveNode = (struct solveNode*) malloc(sizeof(struct solveNode));
        (*solveNode).answer = answer;
        (*solveNode).answerNotFound = answerNotFound;
        (*solveNode).shouldTerminate = shouldTerminate;
        uint8_t* shouldStartOver = (uint8_t*) malloc(sizeof(uint8_t));
        (*solveNode).shouldStartOver = shouldStartOver;
        uint8_t* checkedInterval = (uint8_t*) malloc(sizeof(uint8_t));
        (*solveNode).checkedInterval = checkedInterval;
        // Saving node in array so the solveCoordinator has access to it.
        pointers[i] = solveNode;
        // Create new thread saved in array, providing a node used for communication.
        if (pthread_create(&threads[i], NULL, bruteforce, (void*) pointers[i]) != 0)
            printf("[sc] Creation of pthread failed.\n");
    }
    struct node* node = NULL;
    pthread_mutex_lock(&queue);
    getFirstElement(&node); // Get a request from priority queue.
    pthread_mutex_unlock(&queue);
    // Solving the request if there was one.
    while (node != NULL) {
        // Defining the remaining fields of the nodes, that change for every new request.
        uint64_t interval = ((*node).end - (*node).start) / AMOUNT_OF_SOLVER_THREADS;
        for (int i = 0; i < AMOUNT_OF_SOLVER_THREADS; i++) {
            memcpy(&(*pointers[i]).hash, &(*node).hash, sizeof((*node).hash));
            (*pointers[i]).start = (*node).start + interval * i;
            (*pointers[i]).end = i == AMOUNT_OF_SOLVER_THREADS - 1 ? (*node).end : (*node).start + interval * (i + 1) - 1;
        }
        printf("[sc] Trying to lock, so I can set to 1, broadcast, wait.\n");
        pthread_mutex_lock(&answerMutex);
        // Resetting values of nodes to their default value, now that a new request is about to be solved.
        for (int i = 0; i < AMOUNT_OF_SOLVER_THREADS; i++) {
            *(*pointers[i]).shouldStartOver = 1;
            *(*pointers[i]).checkedInterval = 0;
        }
        printf("[sc] Waiting until all solvers are sleeping.\n");
        *answerNotFound = 1; // Tell the solver-threads that there is a request to solve.
        pthread_cond_broadcast(&waitCond); // Wake up all the solver-threads.
        // Wait until an answer has been found.
        while (*answerNotFound) {
            printf("[sc] Waiting for answer to be found.\n");
            pthread_cond_wait(&answerCond, &answerMutex);
            printf("[sc] I've woken up.\n");
        }
        printf("[sc] Answer found. Now continuing.\n");
        send_response(*answer, (*node).socket); // Return answer.
        pushSolution((*node).hash, *answer); // Save answer for potential later use.
        pthread_mutex_unlock(&answerMutex);
         
        free(node); // Free old node
        pthread_mutex_lock(&queue);
        getFirstElement(&node); // Get a new request to solve.
        pthread_mutex_unlock(&queue);
    }
    printf("[sc] Asking threads to terminate.\n");
    pthread_mutex_lock(&answerMutex);
    *shouldTerminate = 1; // Tell the threads to terminate.
    pthread_cond_broadcast(&waitCond); // Wake up all the solver-threads.
    pthread_mutex_unlock(&answerMutex);
    printf("[sc] Waiting for threads to terminate.\n");
    // Wait for all the solver-threads to have terminated.
    for (int i = 0; i < AMOUNT_OF_SOLVER_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    printf("[sc] Threads terminated.\n");
    // Free the memory allocated in the beginning of this function call
    for (int i = 0; i < AMOUNT_OF_SOLVER_THREADS; i++) {
        free((*pointers[i]).shouldStartOver);
        free((*pointers[i]).checkedInterval);
        free(pointers[i]);
    }
    free(answer);
    free(answerNotFound);
    free(shouldTerminate);

    printf("Solvecoordinator terminating.\n");
}
#endif
#endif