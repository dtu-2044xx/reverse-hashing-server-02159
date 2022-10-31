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
int flags2[MAXTHREADS];
struct node node_array[MAXTHREADS];

pthread_mutex_t change_flags=PTHREAD_MUTEX_INITIALIZER; 

//counter for # of threads ready for new job
sem_t awailable_threads;

int inet_addr(); 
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
        node->end2 = node->end;
        node->start2= node->start;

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
        //locking if no threads are awailable
        //Iterate through all threads
        #if (TEST)
            sem_getvalue(&awailable_threads,&sha_threads_awailable);
            printf("treads awailable: %d \n",sha_threads_awailable);
        #endif
        sem_wait(&awailable_threads);
        #if (TEST)
            sem_getvalue(&awailable_threads,&sha_threads_awailable);
            printf("after wait awailable %d: \n",sha_threads_awailable);
        #endif
        sem_post(&awailable_threads);
       
        for (int i =0; i<MAXTHREADS;i++ ){
            
            //Get the flag
            #if(TEST)
                printf("                worker %d flag value: %d \n",i,flags2[i]);
            #endif
            //If thread is ready
            if (flags2[i]==0){
                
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
                        pthread_mutex_lock(&change_flags);
                        solution_found[index_sha]==0;
                        pthread_mutex_unlock(&change_flags);
                        #if(TEST)
                            printf("            no more workers needed \n");
                        #endif
                        flags2[i]=1;
                        sem_wait(&awailable_threads);
        
                        pthread_mutex_unlock(&flags[i]);
                        break;
                        
                    }                    //Set flag to indicate thread can begin    
                    flags2[i]=1;
                    sem_wait(&awailable_threads);
        
                    pthread_mutex_unlock(&flags[i]);
                        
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
       pthread_mutex_lock(&flags[name]);
       
       struct node* pointer= &node_array[name];
       #if(WORKERTEST)
           printf("                 worker %d working in range %ld to %ld \n",name,pointer->start, pointer->end);
       #endif
       if (bruteforce(pointer)){
          pthread_mutex_lock(&change_flags);
          solution_found[pointer->index_for_sha]=0;
          pthread_mutex_unlock(&change_flags);
          #if(WORKERTEST)
                printf("                Worker %d found solution \n",name);
          #endif
          //sleep(1);

       }
        #if(WORKERTEST)
                printf("                Worker %d done \n",name);
        #endif
        flags2[name]=0;
        sem_post(&awailable_threads);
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
        //setting mutexes
        //flags[i]=PTHREAD_MUTEX_INITIALIZER;
        //setting flags, used to show if thread is awailable
        flags2[i]=0;
        
    }
    //make flag semiphore
    
    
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

