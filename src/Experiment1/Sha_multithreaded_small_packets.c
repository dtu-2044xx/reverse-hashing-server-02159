#include "../messages.h"
#if (EXPERIMENT==1)
#include "../priority-queue.h"
#include "Sha_multithreaded_small_packets.h"
#include <pthread.h>
#include <semaphore.h>
#include "../bruteforce.h"
#include "../event-handler.h"
#include "../solutions.h"
#include "../tcp-connection.h"


struct lookupResult result;

//Arrays for multithreading. We dont stop individual threads, so we need to make a new flag when we start a new solve
int solution_found[MAXTHREADS] ;
//Keep track of the position in the solution found array.
int index_sha;
//Array of flags. used to show if a thread is awailable for work
int thread_ready[MAXTHREADS];
//Nodes used by worker threads
struct node node_array[MAXTHREADS];
//Semiphores to lock flags when changing flag
sem_t change_flags;
//flags, used to set threads in wait condition.
sem_t flags[MAXTHREADS]; 



//int inet_addr(); 
void solveSHAMultithreadedSmallPackets(struct node* node){
    index_sha++;
    if (index_sha>=MAXTHREADS){
        index_sha=0;
    }
    solution_found[index_sha]=1;
    node->index_for_sha=index_sha;
    //Split task in smaller bits, find total range 
    uint64_t range = node->end - node->start;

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
        //Iterate through all threads
        for (int i =0; i<MAXTHREADS;i++ ){
            //Get the flag
            #if(TEST)
                printf("                worker %d flag value: %d \n",i,thread_ready[i]);
            #endif
            //If thread is ready
            if (thread_ready[i]==0){
                #if(TEST)
                    printf("            Worker %d given a task! \n",i);
                #endif
                //Set node in array to the next values to search
                /*for (int j=0;j<SHA256_DIGEST_LENGTH;j++ ){
                    node_array[i].hash[j]=node->hash[j];
                }
                */
                node_array[i]=*node;
                node_array[i].start=current;
                node_array[i].end=current+SEARCH_INTERVAL;
                node_array[i].index_for_sha=node->index_for_sha;
                node_array[i].socket=node->socket;
                        
                        current=current+SEARCH_INTERVAL;
                        if (current>=node->end){
                            node_array[i].end=(node->end)+1;
                            sem_wait(&change_flags);
                            solution_found[index_sha]==0;
                            sem_post(&change_flags);
                            #if(TEST)
                                printf("            no more workers needed \n");
                            #endif
                            
                        }                    //Set flag to indicate thread can begin    
                        thread_ready[i]=1;
                        //sem_post(&flags[i]);
                        sem_post(&flags[i]);
          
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
       sem_wait(&flags[name]);
          
       
       struct node* pointer= &node_array[name];
       #if(WORKERTEST)
           printf("                 worker %d working in range %ld to %ld \n",name,pointer->start, pointer->end);
       #endif
       if (bruteforce(pointer)){
          sem_wait(&change_flags);
          solution_found[pointer->index_for_sha]=0;
          sem_post(&change_flags);
          #if(WORKERTEST)
                printf("                Worker %d found solution \n",name);
          #endif
          //sleep(1);

       }
       #if(WORKERTEST)
                printf("                Worker %d done \n",name);
       #endif

       thread_ready[name]=0;
        
    }
}
void initialize_threads() {
    printf("initializing workers \n");
    index_sha=0;
    for (int i =0; i<MAXTHREADS; i++){
        //setting flags for workers. Used to wake threads
        sem_init(&flags[i],0,0);
        //setting flags, used to show if thread is awailable
        thread_ready[i]=0;
    }
    //make flag semiphore
    sem_init(&change_flags,0,0);
    sem_post(&change_flags);
    //make queue semiphore
    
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
        pthread_create(&thread, NULL, brutethread,arg);
    }
}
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
            if (result.exists){
                #if (TEST)
                    printf("found one in table! \n");
                #endif
                send_response(result.value,node->socket);
            } else{
                    solveSHAMultithreadedSmallPackets(node);        
                
            }
        }

        pthread_mutex_lock(&queue);
        getFirstElement(&node);
        //unlocking queue
    }
    pthread_mutex_unlock(&queue);
    //free(node);
}
#endif

