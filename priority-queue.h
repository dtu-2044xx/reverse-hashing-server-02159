#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void insert(uint8_t hash[], uint64_t start, uint64_t end, uint8_t priority);
struct node *getFirstElement();
void printList();
void printAndRemoveFirstElement();