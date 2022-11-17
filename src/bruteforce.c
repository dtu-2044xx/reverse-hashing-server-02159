#include <string.h>
#include <openssl/sha.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include "priority-queue.h" 
#include "bruteforce.h"
#include "solutions.h"
#include "tcp-connection.h"
#include "unistd.h"

#if (EXPERIMENT == 4 || EXPERIMENT == 6)
uint64_t* bruteforce(uint8_t recvHash[], uint64_t start, uint64_t end, uint64_t* req_answer, pthread_mutex_t* req_answer_mutex) {
    uint64_t answer = start;                                                // Stores all possible answers.
    uint8_t been_found = 0;                                                 // "Boolean" indicating if the answer has been found, even if it was another thread.
    uint64_t* return_answer = NULL;                                         // Pointer to the actual answer (if not null by the end).

    pthread_mutex_lock(req_answer_mutex);                                   // Lock the answer.
    if (req_answer != NULL) been_found = 1;                                 // Check if null, if not then the answer has been found by another thread.
    pthread_mutex_unlock(req_answer_mutex);                                 // Unlock the answer.

    for (answer = start; answer<=end && !been_found; answer++) {            // Try out all possible answers.
        unsigned char valueToHash[sizeof(answer)];                          // Char array of value to hash.
        memcpy(valueToHash, &answer, sizeof(answer));                       // Copy the answer to try into said array.
        uint8_t hash[SHA256_DIGEST_LENGTH];                                 // Stores the SHA256 hashing result.
        SHA256(valueToHash, sizeof(valueToHash), hash);                     // Hash the possible answer.
        int comparisonRes = memcmp(hash, recvHash, SHA256_DIGEST_LENGTH);   // Compare the hash result with the client's hash.
        if (comparisonRes == 0) {                                           // Check if the hashes were equal.
            been_found = 1;                                                 // Indicate the answer has been found.
            pthread_mutex_lock(req_answer_mutex);                           // Lock the answer.
            return_answer = malloc(sizeof(uint8_t));                        // Allocate space for the answer integer.
            *return_answer = answer;                                        // Save the answer value.
            pthread_mutex_unlock(req_answer_mutex);                         // Unlock the answer.
            break;
        };
        pthread_mutex_lock(req_answer_mutex);                               // Lock the answer.
        if (req_answer != NULL) been_found = 1;                             // Check if answer has been found.
        pthread_mutex_unlock(req_answer_mutex);                             // Unlock the answer.
    }
    return return_answer;
}
#elif (EXPERIMENT == 5 || EXPERIMENT == 7)
#include "Experiment5/Split_request_into_threads.h"
extern pthread_mutex_t answerMutex;
extern pthread_cond_t answerCond;
#if (EXPERIMENT == 7)
extern pthread_cond_t waitCond;
extern pthread_cond_t scWaitCond;
#endif
void* bruteforce(void* argument) {
    // how can I make it so it does not check the same interval twice. Cannot simply use isDone,
    // because what if it is set to 1, and answer is found and another is started, then it would need to check its interval.
    printf("[bf,%lu] Starting bruteforce.\n", pthread_self());
    struct solveNode* node = argument;
    #if (EXPERIMENT == 7)
    while (1) {
        // sleep(1);
        // printf("[bf,%lu] Trying to lock to check if should wait.\n", pthread_self());
        pthread_mutex_lock(&answerMutex);
        while ((!*(*node).answerNotFound || *(*node).checkedInterval) && !*(*node).shouldTerminate) {
            printf("[bf,%lu] Waiting for next request.\n", pthread_self());
            pthread_cond_wait(&waitCond, &answerMutex);
            printf("[bf,%lu] I've woken up.\n", pthread_self());
        }
        pthread_mutex_unlock(&answerMutex);
        printf("[bf,%lu] Looking in my interval.\n", pthread_self());
        *(*node).shouldStartOver = 0;
        // Loop through all numbers between start and end.
        for (uint64_t answer = node->start; answer<=node->end && *(*node).answerNotFound && !*(*node).shouldStartOver; answer++) {
    #elif (EXPERIMENT == 5)
        for (uint64_t answer = node->start; answer<node->end; answer++) {
    #endif
            // Convert the number in start to an unsigned char array for the SHA256 method.
            unsigned char valueToHash[sizeof(answer)];
            memcpy(valueToHash, &answer, sizeof(answer));

            // Hash the value.
            uint8_t hash[SHA256_DIGEST_LENGTH];
            SHA256(valueToHash, sizeof(valueToHash), hash);

            // Compare the resulting hash with the received one. Break loop iff they are equal.
            int comparisonRes = memcmp(hash, node->hash, SHA256_DIGEST_LENGTH);
            if (comparisonRes == 0) {
                printf("[bf,%lu] I found the answer.\n", pthread_self());
                pthread_mutex_lock(&answerMutex);
                *(*node).answer = answer;
                *(*node).answerNotFound = 0;
                pthread_cond_signal(&answerCond);
                pthread_mutex_unlock(&answerMutex);
                break;
            }
        }
        #if (EXPERIMENT == 7)
        if (*(*node).shouldTerminate)
            break;
        if (*(*node).answerNotFound && !*(*node).shouldStartOver)
            *(*node).checkedInterval = 1;
        printf("[bf,%lu] Done with my interval.\n", pthread_self());
    }
    printf("[bf,%lu] Terminating.\n", pthread_self());
    #elif (EXPERIMENT == 5)
    while (1) sleep(30);
        #endif
}
#else
int bruteforce(struct node* node) {
    int status=0;
    // Loop through all numbers between start and end.
    for (uint64_t answer = node->start; answer<node->end; answer++) {
        // Convert the number in start to an unsigned char array for the SHA256 method.
        unsigned char valueToHash[sizeof(answer)];
        memcpy(valueToHash, &answer, sizeof(answer));

        // Hash the value.
        uint8_t hash[SHA256_DIGEST_LENGTH];
        SHA256(valueToHash, sizeof(valueToHash), hash);

        // Compare the resulting hash with the received one. Break loop iff they are equal.
        int comparisonRes = memcmp(hash, node->hash, SHA256_DIGEST_LENGTH);
        if (comparisonRes == 0) {
            pushSolution((*node).hash, answer);
            int socket=(*node).socket;
            //free(node); // the fields of the structure can still be accessed after this, so is this done correctly?
            send_response(answer, socket);;
            status=1;
            break;
        }
    }
    return status;
}
#endif