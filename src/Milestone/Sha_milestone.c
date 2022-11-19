#include "../messages.h"
#if (EXPERIMENT==0 || EXPERIMENT==8)
#include <pthread.h>
#include "../priority-queue.h"
#include "Sha_milestone.h"
#include <pthread.h>
#include <semaphore.h>
#include "../bruteforce.h"
#include "../event-handler.h"
#include "../solutions.h"
#include "../tcp-connection.h"
void* solveSHAthread(){
    struct node *node = (struct node*) malloc(sizeof(struct node));    
    getFirstElement(&node);

    if (node == NULL) printf("Node is NULL.\n");
    else {
        //Split task in smaller bits
        uint64_t range = node->end - node->start;
        bruteforce( node);
    }
}

void solveSHA(){
    
    pthread_t findSha;
    pthread_create(&findSha,NULL,solveSHAthread,NULL);

}

#endif