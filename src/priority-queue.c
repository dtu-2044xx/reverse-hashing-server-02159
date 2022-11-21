#include "priority-queue.h"
#include "messages.h"

short listIsEmpty = 1;
struct node *head;
int recieved=0;
int sent=0;
void insert(struct node* newNode, int socket) { // used for inserting a node into the priority queue
    #if (TEST)
        printf("        recieved total: %d \n",++recieved);
    #endif
    (*newNode).socket=socket;
    // if priority queue is empty, set the new node as the head
    if (listIsEmpty) {
        #if(TEST)
            printf("I'm the only element, so I'm the head.\n");
        #endif
        head = newNode;
        (*newNode).next = NULL;
        listIsEmpty = 0;
    }
    // if priority queue is not empty, determine where the node should be
    else {
        #if(TEST)
            printf("I'm not the only node. ");
        #endif
        // if the new node should be the new head
        if ((*newNode).urgency < (*head).urgency) {
            #if(TEST)
                printf("I should be the new head.\n");
            #endif
            (*newNode).next = head;
            head = newNode;
        // otherwise, determine where it should be
        } else {
            struct node **currentNode = &head;
            struct node **nextNode = (*head).next == NULL ? NULL : &((*head).next);
            while (1) {
                if (nextNode == NULL || (*newNode).urgency < (**nextNode).urgency) {
                    (*newNode).next = nextNode == NULL ? NULL : *nextNode;
                    (**currentNode).next = newNode;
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
void getFirstElement(struct node** node) { // used for getting an element from the priority queue
    // if there are no nodes in the priority queue
    if (listIsEmpty) {
        listIsEmpty=2;
        #if (EXPERIMENT == 5 || EXPERIMENT == 7)
            *node = NULL;
        #endif
        return;
    } 
    *node = head;
    #if (TEST)
        printf("        sent total: %d \n",++sent);
    #endif
    // if there is only one node in the priority queue
    if ((*head).next == NULL) {
        head = NULL;
        listIsEmpty = 1;
    // if there are multiple nodes in the priority queue, make the node after the head the new head
    } else {
        #if(TEST)
            printf("Head is not the only node.\n");
        #endif
        head = (*head).next;
    }
}