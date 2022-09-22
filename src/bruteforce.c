#include <string.h>
#include <openssl/sha.h>

#include "bruteforce.h"

uint64_t bruteforce(uint8_t recvHash[], uint64_t start, uint64_t end) {
    
    // Variables for storing the possible and actual answers.
    uint64_t answer;

    // Loop through all numbers between start and end.
    for (answer = start; answer<=end; answer++) {
        //printf("[Bruteforce]: Trying to hash %lu\n", answer);

        // Convert the number in start to an unsigned char array for the SHA256 method.
        unsigned char valueToHash[sizeof(answer)];
        memcpy(valueToHash, &answer, sizeof(answer));

        // Hash the value.
        uint8_t hash[SHA256_DIGEST_LENGTH];
        SHA256(valueToHash, sizeof(valueToHash), hash);

        // Compare the resulting hash with the received one. Break loop iff they are equal.
        int comparisonRes = memcmp(hash, recvHash, SHA256_DIGEST_LENGTH);
        if (comparisonRes == 0) break;
    }

    return answer;
}