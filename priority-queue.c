#include "priority-queue.h"

#define HASH_SIZE 32

struct node {
    uint8_t hash[HASH_SIZE];
    uint64_t start;
    uint64_t end;
    uint64_t urgency;
    struct node *next;
};

short listIsEmpty = 1;
struct node *head;

void insert(uint8_t hash[], uint64_t start, uint64_t end, uint8_t priority) {
    struct node *newNode = malloc(sizeof(struct node));
    // define the fields of the new node
    for (int i = 0; i < HASH_SIZE; i++) {
        (*newNode).hash[i] = hash[i];
    }
    (*newNode).start = start;
    (*newNode).end = end;
    (*newNode).urgency = start <= end ? (end - (start - 1)) / (priority + 1) : (start - (end - 1)) / (priority + 1); // the smaller the priority, the more important it is to solve the request fast. Adding one to priority in case it is zero
    // if list is empty, set the new node as the head
    if (listIsEmpty) {
        printf("I'm the only element, so I'm the head.\n");
        head = newNode;
        (*newNode).next = NULL;
        listIsEmpty = 0;
    }
    // if the new node hasn't already been set as the head
    else {
        printf("I'm not the only node. ");
        // if the new node should be the new head
        if ((*newNode).urgency <= (*head).urgency) {
            printf("I should be the new head.\n");
            (*newNode).next = head;
            head = newNode;
        // otherwise, insert it in the list
        } else {
            struct node **currentNode = malloc(sizeof(struct node*));
            currentNode = &head;
            struct node **nextNode = malloc(sizeof(struct node*));
            nextNode = (*head).next == NULL ? NULL : &((*head).next);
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
            free(currentNode);
            free(nextNode);
        }
    }
}
struct node *getFirstElement() {
    if (listIsEmpty) return NULL;
    struct node *node = head;
    // if the only node is the head, make it null
    if ((*head).next == NULL) {
        printf("Head is the only node.\n");
        head = NULL;
        listIsEmpty = 1;
    // if there are multiple nodes, make the node after the head the new head
    } else {
        printf("Head is not the only node.\n");
        head = (*head).next;
    }
    return node; // this gets freed when freeing node in printAndRemoveFunction???
}
void printList() {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct node *currentNode = head;
    while (currentNode != NULL) {
        for (int i = 0; i < HASH_SIZE; i++) {
            printf("%u,", (*currentNode).hash[i]);
        }
        printf("s = %u", (*currentNode).start);
        printf(", e = %u", (*currentNode).end);
        printf(", u = %u\n", (*currentNode).urgency);
        currentNode = (*currentNode).next;
    }
}
void printAndRemoveFirstElement() { // this should instead pass the information to the bruteforce thread
    struct node *node = getFirstElement(); // this doesn't use extra memory that needs to be freed (is the same as passed from function)???
    if (node == NULL) {
        printf("There are no elements so I can't remove an element.\n");
    } else {
        printf("hash: %u", (*node).hash[0]);
        for (int i = 1; i < HASH_SIZE; i++) {
            printf(",%u", (*node).hash[i]);
        }
        printf("\nstart: %u\n", (*node).start);
        printf("end: %u\n", (*node).end);
        printf("urgency: %u\n", (*node).urgency);
    }
    free(node);
}
int main() {
    printAndRemoveFirstElement();
    uint8_t a[32] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
    insert(a, 1, 101, 2);
    uint8_t b[32] = {0,1,0,45,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
    insert(b, 1, 100, 4);
    // printAndRemoveFirstElement();
    uint8_t c[32] = {9,0,78,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
    insert(c, 1, 100, 3);
    uint8_t d[32] = {1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1};
    insert(d, 1, 100, 1);

    printf("Original list.\n");
    printList();

    // printf("Removing first element.\n");
    // printAndRemoveFirstElement();
    // printf("New list:\n");
    // printList();

    // printf("Removing second element.\n");
    // printAndRemoveFirstElement();
    // printf("New list:\n");
    // printList();

    // printf("Removing third element.\n");
    // printAndRemoveFirstElement();
    // printf("New list:\n");
    // printList();

    // printf("Removing fourth element.\n");
    // printAndRemoveFirstElement();
    // printf("New list:\n");
    // printList();

    // printf("Trying to remove another element.");
    // printAndRemoveFirstElement();
    // printList();
   
    // insert(7, 1, 100, 7);
    // printList();
    uint8_t f[32] = {0,0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1};
    insert(f, 1000000, 2000000, 4);
    printList();
    printAndRemoveFirstElement();
    printAndRemoveFirstElement();
    printList();
    return 0;
}