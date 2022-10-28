#include "fifo-queue.h"
#include <stdint.h>

void push(struct fifo_queue* queue, struct node* req) {
    fifo_n* new_node = malloc(sizeof(fifo_n));
    new_node->req = req;
    new_node->next = NULL;
    if (queue->tail == NULL) queue->head = new_node;
    else queue->tail->next = new_node;
    queue->tail = new_node;
}

struct node* pop(struct fifo_queue* queue) {
    if (queue->head == NULL) return NULL;
    else {
        struct node* res = queue->head->req;
        fifo_n* tmp = queue->head;
        queue->head = queue->head->next;
        if (queue->head == NULL) queue->head = NULL;
        free(tmp);
        return res;
    }
}