#include "../messages.h"
#if (EXPERIMENT==4 || EXPERIMENT == 6)
#include "Multiple_thread_pools_experiment_4.h"
#include "../event-handler.h"

void initialize_thread_pools() {
    // Both are shared by event and all threadpools:
    pthread_mutex_init(&event_mutex,NULL);
    pthread_cond_init(&busy_cond,NULL);

    // Big thread pool:
    big_pool.busy_cond = &busy_cond;                // Used by the pool to signal the event-handler.
    big_queue.push = push;                          // Function to push to queue.
    big_queue.pop = pop;                            // Function to pop from queue.
    big_queue.len = 0;                              // Initial queue length.
    big_queue.head = NULL;                          // Both head and tail should be null initially.
    big_queue.tail = NULL;
    pthread_mutex_init(&big_work_queue_mutex,NULL); // Mutex for acessing the pool's queue.
    pthread_mutex_init(&big_req_answer_mutex,NULL); // Mutex for accesing the answer to a request.
    pthread_cond_init(&big_queue_cond,NULL);        // Used by the event-handler to signal the pool.
    #if (EXPERIMENT == 6)
    sem_init(&big_sync_threads_semaphore,0,0);      // Semaphore for syncing threads when answer is found.
    #endif
    big_pool.thread_amount = BIG_THREAD_POOL_SIZE;  // Setting size of pool.
    big_pool.is_busy = malloc(sizeof(uint8_t));     // "Boolean" for indicating if the pool is busy or not.
    *big_pool.is_busy = 0;
    big_pool.work_queue = &big_queue;               // Work queue
    big_pool.work_queue_mutex = &big_work_queue_mutex;
    big_pool.req_answer_mutex = &big_req_answer_mutex;
    big_pool.queue_cond = &big_queue_cond;
    #if (EXPERIMENT == 6)
    big_pool.sync_threads_semaphore = &big_sync_threads_semaphore;
    #endif
    big_pool.create_threads = create_threads;       // Function for creating pool's threads.
    big_pool.create_threads(&big_pool);             // Create threads

    #if (POOLS > 1)
    // Medium thread pool:
    // Explainations are same as the big pool
    med_pool.busy_cond = &busy_cond;
    med_queue.push = push;
    med_queue.pop = pop;
    med_queue.len = 0;
    med_queue.head = NULL;
    med_queue.tail = NULL;
    pthread_mutex_init(&med_work_queue_mutex,NULL);
    pthread_mutex_init(&med_req_answer_mutex,NULL);
    pthread_cond_init(&med_queue_cond,NULL);
    #if (EXPERIMENT == 6)
    sem_init(&med_sync_threads_semaphore,0,0);
    #endif
    med_pool.thread_amount = MED_THREAD_POOL_SIZE;
    med_pool.is_busy = malloc(sizeof(uint8_t));
    *med_pool.is_busy = 0;
    med_pool.work_queue = &med_queue;
    med_pool.work_queue_mutex = &med_work_queue_mutex;
    med_pool.req_answer_mutex = &med_req_answer_mutex;
    med_pool.queue_cond = &med_queue_cond;
    #if (EXPERIMENT == 6)
    med_pool.sync_threads_semaphore = &med_sync_threads_semaphore;
    #endif
    med_pool.create_threads = create_threads;
    med_pool.create_threads(&med_pool);
    #endif

    #if (POOLS > 2)
    // Small thread pool:
    // Explainations are same as the big pool
    sml_pool.busy_cond = &busy_cond;
    sml_queue.push = push;
    sml_queue.pop = pop;
    sml_queue.len = 0;
    sml_queue.head = NULL;
    sml_queue.tail = NULL;
    pthread_mutex_init(&sml_work_queue_mutex,NULL);
    pthread_mutex_init(&sml_req_answer_mutex,NULL);
    pthread_cond_init(&sml_queue_cond,NULL);
    #if (EXPERIMENT == 6)
    sem_init(&sml_sync_threads_semaphore,0,0);
    #endif
    sml_pool.thread_amount = SML_THREAD_POOL_SIZE;
    sml_pool.is_busy = malloc(sizeof(uint8_t));
    *sml_pool.is_busy = 0;
    sml_pool.work_queue = &sml_queue;
    sml_pool.work_queue_mutex = &sml_work_queue_mutex;
    sml_pool.req_answer_mutex = &sml_req_answer_mutex;
    sml_pool.queue_cond = &sml_queue_cond;
    #if (EXPERIMENT == 6)
    sml_pool.sync_threads_semaphore = &sml_sync_threads_semaphore;
    #endif
    sml_pool.create_threads = create_threads;
    sml_pool.create_threads(&sml_pool);
    #endif
}

void* solveSHA() {
    struct node *node = NULL; 
    pthread_mutex_lock(&queue);   
    getFirstElement(&node);
    pthread_mutex_unlock(&queue);
    if (node == NULL) printf("[event] Node is NULL.\n");
    while (node != NULL) {
        #if (POOLTEST)
            printf("[EVENT] Event awake. Big pool status = %d\nMed pool statuts = %d\nSml pool statuts = %d\n", *big_pool.is_busy, *med_pool.is_busy, *sml_pool.is_busy);
        #endif
        while (node != NULL) {
            if (!*big_pool.is_busy) {                                       // Only push to queue if it is not busy with a different request.
                pthread_mutex_lock(big_pool.work_queue_mutex);
                uint64_t interval = (node->end-node->start)/BIG_POOL_SPLIT; // Interval size of the partitions.
                for (int i=0; i<BIG_POOL_SPLIT; i++) {                      // Split request into partitions and push onto the pool's queue.
                    uint64_t start = node->start + interval * i;
                    uint64_t end = i == BIG_POOL_SPLIT-1 ? node->end : node->start + interval * (i+1) - 1;
                    if (big_queue.len == 0) *big_pool.is_busy = 1;
                    big_queue.push(&big_queue,*node,start,end);
                    #if (POOLTEST)
                        printf("[EVENT] Big pool got pushed, len = %d\n", big_queue.len);
                    #endif
                }
                pthread_mutex_unlock(big_pool.work_queue_mutex);
                pthread_cond_signal(big_pool.queue_cond);                   // Signal the pool that there is work in its queue.
                free(node);
                node = NULL;
            }
            #if (POOLS > 1) 
            else if (!*med_pool.is_busy) {
                pthread_mutex_lock(med_pool.work_queue_mutex);
                uint64_t interval = (node->end-node->start)/MED_POOL_SPLIT;
                for (int i=0; i<MED_POOL_SPLIT; i++) {
                    uint64_t start = node->start + interval * i;
                    uint64_t end = i == MED_POOL_SPLIT-1 ? node->end : node->start + interval * (i+1) - 1;
                    if (med_queue.len == 0) *med_pool.is_busy = 1;
                    med_queue.push(&med_queue,*node,start,end);
                    #if (POOLTEST)
                        printf("[EVENT] Med pool got pushed, len = %d\n", med_queue.len);
                    #endif
                }
                pthread_mutex_unlock(med_pool.work_queue_mutex);
                pthread_cond_signal(med_pool.queue_cond);
                free(node);
                node = NULL;
            }
            #endif
            #if (POOLS > 2)
            else if (!*sml_pool.is_busy) {
                pthread_mutex_lock(sml_pool.work_queue_mutex);
                uint64_t interval = (node->end-node->start)/SML_POOL_SPLIT;
                for (int i=0; i<SML_POOL_SPLIT; i++) {
                    uint64_t start = node->start + interval * i;
                    uint64_t end = i == SML_POOL_SPLIT-1 ? node->end : node->start + interval * (i+1) - 1;
                    if (sml_queue.len == 0) *sml_pool.is_busy = 1;
                    sml_queue.push(&sml_queue,*node,start,end);
                    #if (POOLTEST)
                        printf("[EVENT] Sml pool got pushed, len = %d\n", sml_queue.len);
                    #endif
                }
                pthread_mutex_unlock(sml_pool.work_queue_mutex);
                pthread_cond_signal(sml_pool.queue_cond);
                free(node);
                node = NULL;
            }
            #endif
            else { // If all pools are busy then the event-handler waits until one of them is done, which they signal to the event-handler.
                pthread_mutex_lock(&event_mutex);
                #if (POOLTEST)
                    printf("[EVENT] Event waiting. Big pool status = %d\nMed pool statuts = %d\nSml pool statuts = %d\n\n", *big_pool.is_busy, *med_pool.is_busy, *sml_pool.is_busy);
                #endif
                pthread_cond_wait(&busy_cond, &event_mutex);
                pthread_mutex_unlock(&event_mutex);
            }
        }
        pthread_mutex_lock(&queue);   
        getFirstElement(&node);
        pthread_mutex_unlock(&queue);
    }
}
#endif