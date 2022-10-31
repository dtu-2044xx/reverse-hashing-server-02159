#include "../messages.h"
#if (EXPERIMENT==3)
#include "../priority-queue.h"
#include "Sha_multithreaded_small_packets_no_busy_experiment3.h"
#include <pthread.h>
#include <semaphore.h>
#include "../bruteforce.h"
#include "../event-handler.h"
#include "../solutions.h"
#include "../tcp-connection.h"

pthread_mutex_t flags[MAXTHREADS]=PTHREAD_MUTEX_INITIALIZER; 
struct lookupResult result;
int index_sha;
int sha_threads_awailable;
//Ararys for multithreading
int solution_found[MAXTHREADS*1000] ;
int worker_busy[MAXTHREADS];
struct node node_array[MAXTHREADS];
pthread_mutex_t change_flags=PTHREAD_MUTEX_INITIALIZER; 
//counter for # of threads ready for new job
sem_t awailable_threads;

/* Solves a task by splitting it into smaller pieces.
   Size and number of workers are set in messages.h
*/
void solveSHAMultithreadedSmallPackets(struct node* node){
    //we use this array to signal to the main thread, if a worker found the solution.
    index_sha++;
    if (index_sha>=MAXTHREADS){
        index_sha=0;
    }
    solution_found[index_sha]=1;
    //assign the index to the workers
    node->index_for_sha=index_sha;
    //Split task in smaller bits, find total range 
    
    uint64_t current=node->start;
    while(solution_found[index_sha]==1){
        #if(TEST)
            printf("            inside Solve while loop, range:%ld \n",(current-node->start));
        #endif
        //Check if we have added all intervals to threads
        if ( current>=node->end){
            solution_found[index_sha]==0;
            #if(TEST)
                printf("            breaking while loop \n");
            #endif
            break;
        }
        #if (TEST)
            sem_getvalue(&awailable_threads,&sha_threads_awailable);
            printf("treads awailable: %d \n",sha_threads_awailable);
        #endif
        //locking if no threads are awailable
        sem_wait(&awailable_threads);
        #if (TEST)
            sem_getvalue(&awailable_threads,&sha_threads_awailable);
            printf("after wait awailable %d: \n",sha_threads_awailable);
        #endif
        sem_post(&awailable_threads);
        //Iterate through all threads
        for (int i =0; i<MAXTHREADS;i++ ){
            #if(TEST)
                printf("                worker %d flag value: %d \n",i  worker_busy[i]);
            #endif
            //Check if thread is ready
            if  (worker_busy[i]==0){
                
                #if(TEST)
                    printf("            Worker %d given a task! \n",i);
                #endif
                //Set node in array to the next interval to search
                node_array[i]=*node; //make a copy 
                node_array[i].start=current; //set interval for worker to search
                node_array[i].end=current+SEARCH_INTERVAL; //set end of interval
                current=current+SEARCH_INTERVAL; //increment search interval for next worker
                    if (current>=node->end){ //check if we are done with entire search interval
                        node_array[i].end=(node->end)+1; //decrease the last worker to match end of interval
                        pthread_mutex_lock(&change_flags); 
                        solution_found[index_sha]==0; //Stop while loop
                        pthread_mutex_unlock(&change_flags);
                        #if(TEST)
                            printf("            no more workers needed \n");
                        #endif
                        worker_busy[i]=1; //set worker as busy
                        sem_wait(&awailable_threads);
                        pthread_mutex_unlock(&flags[i]); //wake worker
                        break;
                        
                    }                      
                    worker_busy[i]=1; //set worker as busy
                    sem_wait(&awailable_threads);
        
                    pthread_mutex_unlock(&flags[i]); //wake worker
                        
                }
            }
        }    
}
void *brutethread(void * param){
    int *p = param;
    int name=*p;
   while(1){
       #if(WORKERTEST)
                printf("                Worker %d waiting \n",name);
       #endif
       pthread_mutex_lock(&flags[name]); //wait for a task
       
       struct node* pointer= &node_array[name]; //set pointer to node
       #if(WORKERTEST)
           printf("                 worker %d working in range %ld to %ld \n",name,pointer->start, pointer->end);
       #endif
       if (bruteforce(pointer)){ //call bruteforce and check if solution was found
          pthread_mutex_lock(&change_flags);
          solution_found[pointer->index_for_sha]=0; // set flag for solution found
          pthread_mutex_unlock(&change_flags);
          #if(WORKERTEST)
                printf("                Worker %d found solution \n",name);
          #endif
       }
        #if(WORKERTEST)
                printf("                Worker %d done \n",name);
        #endif
        worker_busy[name]=0; //set worker as awaiable
        sem_post(&awailable_threads); //increment awailable workers semiphore
        #if (TEST)
            sem_getvalue(&awailable_threads,&sha_threads_awailable);
            printf("working treads awailable: %d \n",sha_threads_awailable);
        #endif
    }

    
}
void initialize_threads() {
    printf("initializing workers \n");
    index_sha=0;
    sem_init(&awailable_threads,0,0);
    for (int i =0; i<MAXTHREADS; i++){
        worker_busy[i]=0; //set all workers as awaiable
        
    }
    makeworkers();
    printf("workers initialized \n");
}  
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
   Solve it
   Get next element ect.
*/
void solveSHA(){
    #if(TEST)
        printf("            entering solveSHA \n");
    #endif
    struct node *node = (struct node*) malloc(sizeof(struct node));    
    //locking queue
    pthread_mutex_lock(&queue);
    getFirstElement(&node);
    //unlocking queue
    
    while(listIsEmpty!=2){
        pthread_mutex_unlock(&queue);
      
        //getFirstElement(&node);
        if (node == NULL){
             printf("Node is NULL.\n");
        } else {
            #if(TEST)
                printf("            Node not null,checking list and breaking into pieces \n");
                uint64_t range=(node->end)-(node->start);
                printf("range: %ld \n",range); 
            #endif
            result=lookup(node->hash);
            if (result.exists){ //see if we know the solution
                #if (TEST)
                    printf("found one in table! \n");
                #endif
                send_response(result.value,node->socket); //if we know solution, send response
            } else{
                    solveSHAMultithreadedSmallPackets(node); //call solve with small packets       
            }
        }

        pthread_mutex_lock(&queue);
        getFirstElement(&node); //get new task
        //unlocking queue
    }
    pthread_mutex_unlock(&queue);
}
#endif

