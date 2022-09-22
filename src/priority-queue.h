#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <openssl/sha.h>

struct node {
    uint8_t hash[SHA256_DIGEST_LENGTH];
    uint64_t start;
    uint64_t end;
    uint64_t urgency;
    struct node *next;
    int socket;
};

void insert(uint8_t hash[], uint64_t start, uint64_t end, uint8_t priority, int socket);
void getFirstElement(struct node** node);
// void printList();
// void printAndRemoveFirstElement();