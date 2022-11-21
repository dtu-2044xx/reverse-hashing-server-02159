#include "../messages.h"
#if (EXPERIMENT==99) //only load if FINAL is needed
#include "../priority-queue.h"
#include "final.h"
#include <pthread.h>
#include <semaphore.h>
#include "bruteforceFinal.h"
#include "../event-handler.h"
#include "../solutions.h"
#include "../tcp-connection.h"

pthread_mutex_t worker_busy_mutex[MAXTHREADS]=PTHREAD_MUTEX_INITIALIZER; //Mutex for each worker, to guard the node that is worked on.
struct lookupResult result; //struct to hold already found solutions.

//since workers are not stopped, we need to save solved flags in an array. This is to not get paralllel threads errors.
int index_sha;
int solution_found[MAXTHREADS] ;
int node_size=sizeof(struct node);

int sha_threads_awailable; //tracks how many threads are ready for a new task
int worker_busy[MAXTHREADS]; //Ararys for multithreading
struct node node_array[MAXTHREADS]; //a node for each worker
int updated[MAXTHREADS];
pthread_mutex_t solution_found_mutex=PTHREAD_MUTEX_INITIALIZER;//mutex to guard the solved flag
sem_t awailable_threads; //counter for # of threads ready for new job

/* Solves a task by splitting it into smaller pieces.
   Size and number of workers are set in messages.h
*/
void solveSHAMultithreadedSmallPackets(struct node* node){
    //we use this array to signal to the main thread, if a worker found the solution.
    index_sha++;
    if (index_sha>=MAXTHREADS){ //reset array if we are at the end
        index_sha=0;
    }
    solution_found[index_sha]=1; //set flag to 1, no solution found.
    node->index_for_sha=index_sha;    //assign the index to the workers
    uint64_t current=node->start;    //set the current position as the start of interval
    for (int j=0;j<MAXTHREADS;j++){ //marks all workers as not having the newest node
            updated[j]=1;
                    
        }
    while(solution_found[index_sha]==1){
        if ( current>=node->end){  //Check if we have added all intervals to threads
            solution_found[index_sha]==0;
            break;
        }
        sem_wait(&awailable_threads); //locking if no threads are awailable
        sem_post(&awailable_threads);         //put the semiphore back, so a thread can take it.
        
        for (int i =0; i<MAXTHREADS;i++ ){  //Iterate through all threads
            //Check if thread is ready
            if  (worker_busy[i]==0){
                //Set node in array to the next interval to search
                //memcpy(node_array[i],node*, node_size);
                if (updated[i]){ //check if a node have the newest node, if not, we copy it.
                    memcpy(&node_array[i],node,sizeof(struct node));
                  //  node_array[i]=*node; //make a copy 
                    updated[i]=0;
                }
                node_array[i].start=current; //set interval for worker to search
                node_array[i].end=current+SEARCH_INTERVAL; //set end of interval
                current=current+SEARCH_INTERVAL; //increment search interval for next worker
                    if (current>=node->end){ //check if we are done with entire search interval
                        node_array[i].end=(node->end)+1; //decrease the last worker to match end of interval
                        pthread_mutex_lock(&solution_found_mutex); 
                        solution_found[index_sha]==0; //Stop while loop
                        pthread_mutex_unlock(&solution_found_mutex);
                        worker_busy[i]=1; //set worker as busy
                        sem_wait(&awailable_threads);
                        pthread_mutex_unlock(&worker_busy_mutex[i]); //wake worker
                        break;
                        
                    }                      
                    worker_busy[i]=1; //set worker as busy
                    sem_wait(&awailable_threads);
                    pthread_mutex_unlock(&worker_busy_mutex[i]); //wake worker
                        
                }
            }
        }    
}
/* Brutethread
   This is the worker thread.
   It waits for a signal from the event-handler, then it wakes up
   looks for solution in the given node.
   If found, it sets the solution found flag and ends.
   Goes to sleep.

*/
void *brutethread(void * param){
    int *p = param;
    int name=*p;
    while(1){
        pthread_mutex_lock(&worker_busy_mutex[name]); //wait for a task
        struct node* pointer= &node_array[name]; //set pointer to node
        if (bruteforceFinal(pointer)){ //call bruteforce and check if solution was found
            pthread_mutex_lock(&solution_found_mutex);
            solution_found[pointer->index_for_sha]=0; // set flag for solution found
            pthread_mutex_unlock(&solution_found_mutex);
        }
        worker_busy[name]=0; //set worker as awaiable
        sem_post(&awailable_threads); //increment awailable workers semiphore
    }
}
/*Initialize threads
  Setup each worker and semiphore and flags.
*/
void initialize_threads() {
    printf("initializing workers \n");
    index_sha=0;
    sem_init(&awailable_threads,0,0);
    for (int i =0; i<MAXTHREADS; i++){
        worker_busy[i]=0; //set all workers as awaiable
        updated[i]=0;
    }
    makeworkers();
    printf("workers initialized \n");
}  
/* Makeworkers
   Make worker threads
*/
void makeworkers(){
     pthread_t thread;
    for ( int i = 0; i < MAXTHREADS; i++ ) {
        int *arg = malloc(sizeof(i)); 
        if ( arg == NULL ) {
            fprintf(stderr, "Couldn't allocate memory for thread arg.\n");
            exit(EXIT_FAILURE);
        }
        *arg = i;
        pthread_create(&thread, NULL, brutethread,arg); //create the thread
    }
}
/* Main solve function
   Gets an element from the queue
   Send it to solveSHAMultithreadedSmallPackets
   When solved, get next element ect.
   If no more elemets are in queue, go back to sleep
*/
void solveSHA(){
    struct node *node = (struct node*) malloc(sizeof(struct node));    
    pthread_mutex_lock(&queue);     //locking queue
    getFirstElement(&node); //get next element in queue
    while(listIsEmpty!=2){
        pthread_mutex_unlock(&queue); //unlocking queue
        if (node == NULL){
             printf("Node is NULL.\n");
        } else {
            result=lookup(node->hash); //look for previous solution
            if (result.exists){ //see if we know the solution
                send_response(result.value,node->socket); //if we know solution, send response
            } else{
                    solveSHAMultithreadedSmallPackets(node); //call solve with small packets       
            }
        }
        pthread_mutex_lock(&queue); //locking queue
        getFirstElement(&node); //get new task
    }
    pthread_mutex_unlock(&queue);     //unlocking queue
}
#endif //only load if experiment 3 is needed

