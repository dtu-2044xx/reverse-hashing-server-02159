#include "../messages.h"
#if (EXPERIMENT==4 || EXPERIMENT == 6)
#include "Multiple_thread_pools_experiment_4.h"
#include "../event-handler.h"

void initialize_thread_pools() {
    pthread_mutex_init(&event_mutex,NULL);

    pthread_cond_init(&busy_cond,NULL);// Shared by event and all threadpools.
    test_pool_2.busy_cond = &busy_cond;
    test_pool.busy_cond = &busy_cond;

    // Big thread pool:
    test_queue.push = push;
    test_queue.pop = pop;
    test_queue.len = 0;
    test_queue.head = NULL;
    test_queue.tail = NULL;
    pthread_mutex_init(&work_queue_mutex,NULL);
    pthread_mutex_init(&req_answer_mutex,NULL);
    pthread_cond_init(&queue_cond,NULL);
    #if (EXPERIMENT == 6)
    sem_init(&sync_threads_semaphore_big,0,0);
    #endif
    test_pool.thread_amount = THREAD_POOL_SIZE_BIG;
    test_pool.is_busy = malloc(sizeof(uint8_t));
    *test_pool.is_busy = 0;
    test_pool.work_queue = &test_queue;
    test_pool.work_queue_mutex = &work_queue_mutex;
    test_pool.req_answer_mutex = &req_answer_mutex;
    test_pool.queue_cond = &queue_cond;
    #if (EXPERIMENT == 6)
    test_pool.sync_threads_semaphore = &sync_threads_semaphore_big;
    #endif
    test_pool.create_threads = create_threads;
    test_pool.create_threads(&test_pool);

    // Medium thread pool:
    test_queue_2.push = push;
    test_queue_2.pop = pop;
    test_queue_2.len = 0;
    test_queue_2.head = NULL;
    test_queue_2.tail = NULL;
    pthread_mutex_init(&work_queue_mutex_2,NULL);
    pthread_mutex_init(&req_answer_mutex_2,NULL);
    pthread_cond_init(&queue_cond_2,NULL);
    #if (EXPERIMENT == 6)
    sem_init(&sync_threads_semaphore_med,0,0);
    #endif
    test_pool_2.thread_amount = THREAD_POOL_SIZE_MED;
    test_pool_2.is_busy = malloc(sizeof(uint8_t));
    *test_pool_2.is_busy = 0;
    test_pool_2.work_queue = &test_queue_2;
    test_pool_2.work_queue_mutex = &work_queue_mutex_2;
    test_pool_2.req_answer_mutex = &req_answer_mutex_2;
    test_pool_2.queue_cond = &queue_cond_2;
    #if (EXPERIMENT == 6)
    test_pool_2.sync_threads_semaphore = &sync_threads_semaphore_med;
    #endif
    test_pool_2.create_threads = create_threads;
    test_pool_2.create_threads(&test_pool_2);
}

void* solveSHA() {
    struct node *node = NULL; 
    pthread_mutex_lock(&queue);   
    getFirstElement(&node);
    pthread_mutex_unlock(&queue);
    if (node == NULL) printf("[event] Node is NULL.\n");
    while (node != NULL) {
        //printf("%ld\n",node->urgency);
        #if (TEST)
            printf("Event awake. Big pool status = %d\nMed pool statuts = %d\n", *test_pool.is_busy, *test_pool_2.is_busy);
        #endif
        while (node != NULL) {
            if (!*test_pool.is_busy) {
                pthread_mutex_lock(test_pool.work_queue_mutex);
                uint64_t interval = (node->end-node->start)/BIG_POOL_SPLIT;
                for (int i=0; i<BIG_POOL_SPLIT; i++) {
                    uint64_t start = node->start + interval * i;
                    uint64_t end = i == BIG_POOL_SPLIT-1 ? node->end : node->start + interval * (i+1) - 1;
                    if (test_queue.len == 0) *test_pool.is_busy = 1;
                    test_queue.push(&test_queue,*node,start,end);
                    #if (TEST)
                        printf("Big pool got pushed, len = %d\n", test_queue.len);
                    #endif
                }
                pthread_mutex_unlock(test_pool.work_queue_mutex);
                pthread_cond_signal(test_pool.queue_cond);
                free(node);
                node = NULL;
            } else if (!*test_pool_2.is_busy) {
                pthread_mutex_lock(test_pool_2.work_queue_mutex);
                uint64_t interval = (node->end-node->start)/MED_POOL_SPLIT;
                for (int i=0; i<MED_POOL_SPLIT; i++) {
                    uint64_t start = node->start + interval * i;
                    uint64_t end = i == MED_POOL_SPLIT-1 ? node->end : node->start + interval * (i+1) - 1;
                    if (test_queue_2.len == 0) *test_pool_2.is_busy = 1;
                    test_queue_2.push(&test_queue_2,*node,start,end);
                    #if (TEST)
                        printf("Med pool got pushed, len = %d\n", test_queue_2.len);
                    #endif
                }
                pthread_mutex_unlock(test_pool_2.work_queue_mutex);
                pthread_cond_signal(test_pool_2.queue_cond);
                free(node);
                node = NULL;
            } else {
                pthread_mutex_lock(&event_mutex);
                #if (TEST)
                    printf("Event waiting. Big pool status = %d\nMed pool statuts = %d\n\n", *test_pool.is_busy, *test_pool_2.is_busy);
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