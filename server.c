#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <openssl/sha.h>

#include "bruteforce.h"

int main() {
    uint8_t recvHash[32];
    uint64_t start = 1;
    uint64_t end = 18446744073709551615u;
    uint64_t var = (uint64_t) 11037; // Choose value to hash
    unsigned char value[sizeof(var)];
    memcpy(value, &var, sizeof(var));
    SHA256(value, sizeof(value), recvHash);
    uint64_t answer = bruteforce(recvHash, start, end);
    printf("%ld\n", answer);

    return 0;
}