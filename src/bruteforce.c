#include <string.h>
#include <openssl/sha.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#include "bruteforce.h"

uint64_t* bruteforce(uint8_t recvHash[], uint64_t start, uint64_t end, uint64_t* req_answer, pthread_mutex_t* req_answer_mutex) {
    printf("[BRUTEFORCE] Starting bruteforce\n");
    // Variables for storing the possible and actual answers.
    uint64_t answer;
    uint8_t been_found = 0;
    uint64_t* return_answer = NULL;

    pthread_mutex_lock(req_answer_mutex);
    if (req_answer != NULL) been_found = 1;
    pthread_mutex_unlock(req_answer_mutex);

    // Loop through all numbers between start and end.
    printf("[BRUTEFORCE] Starting loop. Been found = %d\n", been_found);
    for (answer = start; answer<=end && !been_found; answer++) {
        // printf("[BRUTEFORCE]: Trying to hash %lu\n", answer);

        // Convert the number in start to an unsigned char array for the SHA256 method.
        unsigned char valueToHash[sizeof(answer)];
        memcpy(valueToHash, &answer, sizeof(answer));

        // Hash the value.
        uint8_t hash[SHA256_DIGEST_LENGTH];
        SHA256(valueToHash, sizeof(valueToHash), hash);

        // Compare the resulting hash with the received one. Break loop iff they are equal.
        int comparisonRes = memcmp(hash, recvHash, SHA256_DIGEST_LENGTH);
        if (comparisonRes == 0) {
            printf("[BRUTEFORCE] Found the answer: %ld\n", answer);
            been_found = 1;
            pthread_mutex_lock(req_answer_mutex);
            return_answer = malloc(sizeof(uint8_t));
            *return_answer = answer;
            pthread_mutex_unlock(req_answer_mutex);
            break;
        };
        pthread_mutex_lock(req_answer_mutex);
        if (req_answer != NULL) been_found = 1;
        pthread_mutex_unlock(req_answer_mutex);
    }
    printf("[BRUTEFORCE] Loop ended. Been found = %d = %p\n", been_found, req_answer);
    return return_answer;
}