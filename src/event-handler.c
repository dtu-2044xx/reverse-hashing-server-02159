#include <pthread.h>
#include <stdio.h>
#include "event-handler.h"
#include "bruteforce.h"
#include "priority-queue.h"
#include "parse-request.h"
#include "tcp-connection.h"
#include "messages.h"
#include "solutions.h"
#include <semaphore.h>

/* Event_handler is used for internal communication of the server
   
*/

//Ararys for multithreading
int solution_found[MAXTHREADS*1000] ;
struct lookupResult result;
int index_sha;
sem_t change_flags;
sem_t queue;
pthread_mutex_t flags[MAXTHREADS]=PTHREAD_MUTEX_INITIALIZER; 
int flags2[MAXTHREADS];
struct node node_array[MAXTHREADS];

int test_amount_package=0;
pthread_mutex_t message_revieved_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t message_recieved_cond = PTHREAD_COND_INITIALIZER;
int message_initialized =0;

 
void solveSHA(){
    #if(TEST)
        printf("            entering solveSHA \n");
    #endif
    struct node *node = (struct node*) malloc(sizeof(struct node));    
    //locking queue
    sem_wait(&queue);
    getFirstElement(&node);
    //unlocking queue
    
    while(listIsEmpty!=2){
    sem_post(&queue);
      
    //getFirstElement(&node);
    if (node == NULL) printf("Node is NULL.\n");
    else {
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
                            sem_wait(&change_flags);
                            solution_found[index_sha]==0;
                            sem_post(&change_flags);
                            #if(TEST)
                                printf("            no more workers needed \n");
                            #endif
                            
                        }                    //Set flag to indicate thread can begin    
                        flags2[i]=1;
                        //sem_post(&flags[i]);
                        pthread_mutex_unlock(&flags[i]);
                        
                    }
                }
            }
        }

        }
        //bruteforce( node);
    sem_wait(&queue);
    getFirstElement(&node);
    //unlocking queue
        
    }
    sem_post(&queue);
    
    //free(node);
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

       flags2[name]=0;
        
    }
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
void initialize_threads() {
    printf("initializing workers \n");
    index_sha=0;
    for (int i =0; i<MAXTHREADS; i++){
        //setting mutexes
        //flags[i]=PTHREAD_MUTEX_INITIALIZER;
        //setting flags, used to show if thread is awailable
        flags2[i]=0;
    }
    //make flag semiphore
    sem_init(&change_flags,0,0);
    sem_post(&change_flags);
    //make queue semiphore
    sem_init(&queue,0,0);
    sem_post(&queue);
    
    makeworkers();
    printf("workers initialized \n");
}  

void *event_handle(void * ptr){
    initialize_threads();
        
    while(1){
    
        pthread_mutex_lock(&message_revieved_lock);
        while(message_initialized==0){
            pthread_cond_wait(&message_recieved_cond,&message_revieved_lock);
        }
        pthread_mutex_unlock(&message_revieved_lock);
        
        
        solveSHA();
        #if(TEST)
        printf("Done queueing: %d \n",test_amount_package);
        #endif
        #if(TEST)
            printf("unlocked \n");
            printf("returning to wait state \n");
        #endif
        message_initialized=0;
        
    }
}

int gotMessage(char message[PACKET_REQUEST_SIZE], int socket){
    
    pthread_mutex_lock(&message_revieved_lock);
   
    socket;
    struct node *newNode = (struct node*) malloc(sizeof(struct node));
    *newNode = parse_request(message);
    // make sure everything works if there are multiple things in the priority queue
    #if(TEST)
        printf("queueing \n");
    #endif
    
    //Locking queue to work on it
    sem_wait(&queue);
    insert(newNode, socket);
    //unlocking queue
    sem_post(&queue);
    message_initialized=1;

    pthread_cond_signal(&message_recieved_cond);
        
    pthread_mutex_unlock(&message_revieved_lock);
    
}
