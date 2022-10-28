#ifndef FIFO
#define FIFO
#include "priority-queue.h"

typedef struct fifo_node {
    struct node* req;
    struct fifo_node* next;
} fifo_n;

typedef struct fifo_queue {
    fifo_n* head;
    fifo_n* tail;
    void (*push)(struct fifo_queue*, struct node*);
    struct node* (*pop)(struct fifo_queue*);
} fifo_q;

void push(struct fifo_queue* queue, struct node* req);
struct node* pop(struct fifo_queue* queue);
#endif