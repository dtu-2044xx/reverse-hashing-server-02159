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
    uint8_t hash[SHA256_DIGEST_LENGTH];                                     // Stores the SHA256 hashing result.
    unsigned char valueToHash[8];                                           // Char array of value to hash.

    pthread_mutex_lock(req_answer_mutex);                                   // Lock the answer.
    if (req_answer != NULL) return return_answer;                           // Check if null, if not then the answer has been found by another thread.
    pthread_mutex_unlock(req_answer_mutex);                                 // Unlock the answer.

    for (answer = start; answer<=end && !been_found; answer++) {            // Try out all possible answers.
        memcpy(valueToHash, &answer, sizeof(answer));                       // Copy the answer to try into said array.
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
    printf("[bf,%lu] Starting bruteforce.\n", pthread_self());
    struct solveNode* node = argument;
    
    #if (EXPERIMENT == 7)
    while (1) {
        printf("[bf,%lu] Trying to lock to check if should wait.\n", pthread_self());
        pthread_mutex_lock(&answerMutex);
        // If the thread should not terminate and
        // the answer has been found or thread has already checked its interval
        while ((!*(*node).answerNotFound || *(*node).checkedInterval) && !*(*node).shouldTerminate) {
            printf("[bf,%lu] Waiting for next request.\n", pthread_self());
            pthread_cond_wait(&waitCond, &answerMutex); // Wait until there is a new request to solve.
            printf("[bf,%lu] I've woken up.\n", pthread_self());
        }
        pthread_mutex_unlock(&answerMutex);
        printf("[bf,%lu] Looking in my interval.\n", pthread_self());
        *(*node).shouldStartOver = 0;
    #endif
        uint8_t hash[SHA256_DIGEST_LENGTH];
        unsigned char valueToHash[8];
        uint64_t start = node->start;
        uint64_t end = node->end;

        // Loop through all numbers between start and end.
    #if (EXPERIMENT == 7)
        for (uint64_t answer = start; answer <= end && *(*node).answerNotFound && !*(*node).shouldStartOver; answer++) { //??? if doing ++ before is correct, change it here
    #elif (EXPERIMENT == 5)
        for (uint64_t answer = start; answer <= end; answer++) { //??? if doing ++ before is correct, change it here
    #endif
            // Copy the integer value to a char array.
            memcpy(valueToHash, &answer, 8);

            // Hash the value.
            SHA256(valueToHash, 8, hash);

            // Compare the resulting hash with the received one. Break loop iff they are equal.
            if ((memcmp(hash, node->hash, SHA256_DIGEST_LENGTH)) == 0) {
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
    uint8_t hash[SHA256_DIGEST_LENGTH];
    unsigned char valueToHash[8];
    uint64_t start = node->start;
    uint64_t end = node->end;

    // Loop through all numbers between start and end.
    for (uint64_t answer = start; answer < end; ++answer) { //??? Why add before and not after? Don't we miss the first one?
       
        // Copy the integer value to a char array.
        memcpy(valueToHash, &answer, 8);

        // Hash the value.
        SHA256(valueToHash, 8, hash);

        // Compare the resulting hash with the received one. Break loop iff they are equal.
        if ((memcmp(hash, node->hash, SHA256_DIGEST_LENGTH)) == 0) {
            pushSolution(node->hash, answer);
            //free(node); // the fields of the structure can still be accessed after this, so is this done correctly?
            send_response(answer, node->socket);
            status=1;
            break;
        }
    }
    return status;
}

#endif