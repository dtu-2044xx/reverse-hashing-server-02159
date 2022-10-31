#ifndef FIFO
#define FIFO
#include "priority-queue.h"

typedef struct fifo_node {
    struct node* req;       // A request partition.
    struct fifo_node* next; // Next element in the queue.
} fifo_n;

typedef struct fifo_queue {
    fifo_n* head;                                                       // Pointer to the queue's head element.
    fifo_n* tail;                                                       // Pointer to the queue's tail element.
    int len;                                                            // Length of the queue.
    void (*push)(struct fifo_queue*, struct node, uint64_t, uint64_t);  // Method for pushing to the queue.
    struct node (*pop)(struct fifo_queue*);                             // Method for popping from the queue.
} fifo_q;

void push(struct fifo_queue* queue, struct node req, uint64_t start, uint64_t end);
struct node pop(struct fifo_queue* queue);
#endif