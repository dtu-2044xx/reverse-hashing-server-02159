#include <string.h>
#include <openssl/sha.h>
#include "priority-queue.h" 
#include "bruteforce.h"
#include "solutions.h"
#include "tcp-connection.h"

int bruteforce(struct node* node) {
    int status=0;
    // Variables for storing the possible and actual answers.
    uint64_t answer;
    // Loop through all numbers between start and end.
    for (answer = node->start; answer<node->end; answer++) {
        //printf("[Bruteforce]: Trying to hash %lu\n", answer);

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
            uint64_t solut= answer - node->start2;
            printf("found solution: %ld \n",solut);
            send_response(answer, socket);
            status=1;
            break;
        }
    }
    return status;
}