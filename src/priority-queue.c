#include "priority-queue.h"
#include "messages.h"

short listIsEmpty = 1;
struct node *head;

void insert(uint8_t hash[], uint64_t start, uint64_t end, uint8_t priority, int socket) {
    struct node *newNode = (struct node*) malloc(sizeof(struct node));
    // define the fields of the new node
    for (int i = 0; i < SHA256_DIGEST_LENGTH; i++) {
        (*newNode).hash[i] = hash[i];
    }
    (*newNode).start = start;
    (*newNode).end = end;
    (*newNode).urgency = start <= end ? (end - (start - 1)) / (priority + 1) : (start - (end - 1)) / (priority + 1); // the smaller the priority, the more important it is to solve the request fast. Adding one to priority in case it is zero
    (*newNode).socket=socket;
    // if list is empty, set the new node as the head
    if (listIsEmpty) {
        #if(TEST)
            printf("I'm the only element, so I'm the head.\n");
        #endif
        head = newNode;
        (*newNode).next = NULL;
        listIsEmpty = 0;
    }
    // if the new node hasn't already been set as the head
    else {
        #if(TEST)
            printf("I'm not the only node. ");
        #endif
        // if the new node should be the new head
        if ((*newNode).urgency <= (*head).urgency) {
            #if(TEST)
                printf("I should be the new head.\n");
            #endif
            (*newNode).next = head;
            head = newNode;
        // otherwise, insert it in the list
        } else {
            struct node **currentNode = &head;
            struct node **nextNode = (*head).next == NULL ? NULL : &((*head).next);
            while (1) {
                if (nextNode == NULL || (*newNode).urgency <= (**nextNode).urgency) {
                    (*newNode).next = nextNode == NULL ? NULL : *nextNode;
                    (**currentNode).next = newNode; // changing the order of this line and the one above makes the new node point to itself
                    break;
                } else {
                    currentNode = nextNode;
                    nextNode = (**nextNode).next == NULL ? NULL : &((**nextNode).next);
                }
            }
        }
    }
    #if(TEST)
        printf("Done with insert.\n");
    #endif
}
void getFirstElement(struct node** node) {
    if (listIsEmpty) return;
    *node = head;
    if ((*head).next == NULL) {
        head = NULL;
        listIsEmpty = 1;
    // if there are multiple nodes, make the node after the head the new head
    } else {
        #if(TEST)
            printf("Head is not the only node.\n");
        #endif
        head = ((*head).next);
    }
}