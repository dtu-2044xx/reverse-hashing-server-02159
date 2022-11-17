#ifndef SPLIT_REQUEST_INTO_THREADS
#define SPLIT_REQUEST_INTO_THREADS

#include <pthread.h>
#include <string.h>
#include "../priority-queue.h"
#include "../event-handler.h"
#include "../solutions.h"
#include "../tcp-connection.h"
#include "../bruteforce.h"

struct solveNode {
    uint8_t hash[SHA256_DIGEST_LENGTH];
    uint64_t start;
    uint64_t end;
    uint64_t* answer;
    uint8_t* answerNotFound;
    #if (EXPERIMENT == 7)
    uint8_t* shouldTerminate;
    uint8_t* shouldStartOver;
    uint8_t* checkedInterval;
    #endif
};

void* solveSHA();
#endif