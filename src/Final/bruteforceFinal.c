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
    uint8_t hash[SHA256_DIGEST_LENGTH];
    uint64_t end = node->end;
    uint64_t answer = node->start;
    uint64_t* answer_pointer = &answer;

    //uint8_t hash[SHA256_DIGEST_LENGTH]; //value to give to SHA256
    unsigned char* valueToHash;//pointer to value
    valueToHash=(unsigned char*) answer_pointer;//set the pointer to the answer.
    
    // Loop through all numbers between start and end.
    for (answer; answer < end; answer++) {
        SHA256(valueToHash, 8, hash);    // Hash the value.
        if (hash[0] == node->hash[0]) {    // Compare the resulting hash with the received one. Break loop iff they are equal.
            if (hash[1] == node->hash[1]) {    // Compare the resulting hash with the received one. Break loop iff they are equal.
                if (hash[2] == node->hash[2]) {    // Compare the resulting hash with the received one. Break loop iff they are equal.
           
                    if ((memcmp(hash, node->hash, SHA256_DIGEST_LENGTH)) == 0) {    // Compare the resulting hash with the received one. Break loop iff they are equal.
                        pushToHashTable(node->hash, answer); //send solution to index.
                        send_response(answer, node->socket); //send responce to client, through tcp_connection.h
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
