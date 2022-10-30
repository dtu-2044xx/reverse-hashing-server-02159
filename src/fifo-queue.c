#include "fifo-queue.h"
#include <stdint.h>

void push(struct fifo_queue* queue, struct node req, uint64_t start, uint64_t end) {
    fifo_n* new_node = malloc(sizeof(fifo_n));      // Allocate space for the queue-node and the request partition.
    new_node->req = malloc(sizeof(req));
    *new_node->req = req;                           // Partition becomes a copy of the original request.
    new_node->req->start = start;                   // Set the partitions start and end values.
    new_node->req->end = end;
    new_node->next = NULL;                          // The partition becomes the new tail of the queue. Unless it is empty, then it becomes the head too.
    if (queue->tail == NULL) queue->head = new_node;
    else queue->tail->next = new_node;
    queue->tail = new_node;
    queue->len++;                                   // Increase the queue's current size by one.
}

struct node pop(struct fifo_queue* queue) {
    struct node rtn = *queue->head->req;            // Copy the values of the request partition, which is returned at the end.
    fifo_n* tmp = queue->head;                      // Make pointer to the queue-node being popped.
    queue->head = queue->head->next;                // Make the queue's new head the next element after the popped one.
    if (queue->head == NULL) queue->tail = NULL;    // If the queue is now empty, then both the head and tail should be null.
    free(tmp);                                      // Free the memory the queue-node and partition used on the heap.
    queue->len--;                                   // Decrease queue's current size by one.
    return rtn;
}