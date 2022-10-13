#include <pthread.h>

#include "event-handler.h"
#include "bruteforce.h"
#include "priority-queue.h"
#include "parse-request.h"
#include "tcp-connection.h"
#include "messages.h"
#include "solutions.h"
#include <semaphore.h>


//Ararys for multithreading
int solution_found[MAXTHREADS] ;
struct lookupResult result;
int index_sha;
sem_t flags[MAXTHREADS]; 
int flags2[MAXTHREADS];
struct node node_array[MAXTHREADS];

int test_amount_package=0;
pthread_mutex_t message_revieved_lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t message_recieved_cond = PTHREAD_COND_INITIALIZER;
int message_initialized =0;

 
void* solveSHA(){
    #if(TEST)
        printf("            entering solveSHA \n");
    #endif
    struct node *node = (struct node*) malloc(sizeof(struct node));    
    getFirstElement(&node);

    if (node == NULL) printf("Node is NULL.\n");
    else {
        #if(TEST)
        printf("            Node not null,checking list and breaking into pieces \n");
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
                        for (int j=0;j<SHA256_DIGEST_LENGTH;j++ ){
                            node_array[i].hash[j]=node->hash[j];
                        }
                        node_array[i].start=current;
                        node_array[i].end=current+SEARCH_INTERVAL;
                        node_array[i].index_for_sha=node->index_for_sha;
                        node_array[i].socket=node->socket;
                        
                        current=current+SEARCH_INTERVAL;
                        if (current>=node->end){
                            node_array[i].end=node->end;
                            solution_found[index_sha]==0;
                            sem_post(&flags[i]);
                            #if(TEST)
                                printf("            no more workers needed \n");
                            #endif
                            break;
                        }
                    //Set flag to indicate thread can begin    
                        flags2[i]=1;
                        sem_post(&flags[i]);
                    }
                }
            }
        }


        //bruteforce( node);
        
    }
    free(node);
}
void* brutethread(int* i){
    while(1){
       #if(WORKERTEST)
                //printf("                Worker %d waiting \n",*i);
       #endif
             
       sem_wait(&flags[*i]);
       struct node* pointer= &node_array[*i];
       #if(WORKERTEST)
           //printf("                 worker %d working in range %d to %d \n",i,pointer->start, pointer->end);
       #endif
       if (bruteforce(pointer)){
          solution_found[pointer->index_for_sha]=0;
          #if(WORKERTEST)
                printf("                Worker %d found solution \n",*i);
          #endif
       }
       #if(WORKERTEST)
                //printf("                Worker %d done \n",*i);
       #endif
       flags2[*i]=0;
       //sem_post(&flags[*i]);
        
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
        pthread_create(&thread, 0, brutethread, arg);
    }
}
void initialize_threads() {
    printf("initializing workers \n");
    index_sha=0;
    for (int i =0; i<MAXTHREADS; i++){
        sem_init(&flags[i],0,0);
        flags2[i]=0;
    }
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
    
        
        network_package_recieved1();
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
    insert(newNode, socket);
    
    message_initialized=1;

    pthread_cond_signal(&message_recieved_cond);
        
    pthread_mutex_unlock(&message_revieved_lock);
    
}

int network_package_recieved1() {
    // solvesha();
    pthread_t findSha;
    pthread_create(&findSha,NULL,solveSHA,NULL);
   
    #if(TEST)
        printf("Done queueing: %d \n",test_amount_package);
    #endif
    pthread_mutex_unlock(&message_revieved_lock);
    #if(TEST)
        printf("unlocked \n");
        printf("returning to wait state \n");
    #endif
    return 0;
}
