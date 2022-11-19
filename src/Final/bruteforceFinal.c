#include <string.h>
#include <openssl/sha.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include "../priority-queue.h" 
#include "bruteforceFinal.h"
#include "../solutions.h"
#include "../tcp-connection.h"
#include "unistd.h"
#include "../Experiment8/hash-table.h"

int bruteforceFinal(struct node* node) {
    int status=0;
    int count = 0;
    uint8_t hash[SHA256_DIGEST_LENGTH];
    unsigned char valueToHash[8];
    uint64_t start = node->start;
    uint64_t end = node->end;

    // Loop through all numbers between start and end.
    for (uint64_t answer = start; answer < end; answer++) {
       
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
