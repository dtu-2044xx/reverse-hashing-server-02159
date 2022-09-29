#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include "messages.h"
//structures
struct node {
    uint8_t hash[SHA256_DIGEST_LENGTH];
    uint64_t start;
    uint64_t end;
    uint64_t urgency;
    struct node *next;
    int socket;
};