#ifndef PRIORITY
#define PRIORITY

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <openssl/sha.h>

struct node {
    uint8_t hash[SHA256_DIGEST_LENGTH];
    uint64_t start;
    uint64_t end;
    uint64_t urgency;
    uint64_t end2;
    uint64_t start2;
    struct node *next;
    int socket;
    int index_for_sha;
};
short listIsEmpty;
void insert(struct node* node, int socket);
void getFirstElement(struct node** node);

#endif