#ifndef SPLIT_REQUEST_INTO_THREADS
#define SPLIT_REQUEST_INTO_THREADS

#include <pthread.h>
#include "../priority-queue.h"
#include "../event-handler.h"
#include "../solutions.h"
#include "../tcp-connection.h"
#include "../bruteforce.h"
#include <string.h>
#include "unistd.h"

struct solveNode {
    uint8_t hash[SHA256_DIGEST_LENGTH];
    uint64_t start;
    uint64_t end;
    uint64_t* answer;
    uint8_t* answerNotFound;
};

void* solveSHA();
// void* solveSubRequest(void* argument);
#endif