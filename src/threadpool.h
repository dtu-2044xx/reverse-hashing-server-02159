#ifndef THREADPOOL
#define THREADPOOL
#include <pthread.h>
#include <semaphore.h>
#include "fifo-queue.h"

typedef struct thread_pool {
    uint8_t thread_amount;                          // Amount of threads in the pool.
    pthread_t* thread_pool;                         // Pointer to the pthread_t array.
    fifo_q* work_queue;                             // Pointer to the work queue.
    uint64_t* req_answer;                           // Pointer to the answer to the current request.
    uint8_t* is_busy;                               // Pointer to a "boolean" saying if the pool is busy or not.
    pthread_mutex_t* work_queue_mutex;              // Mutex for accessing the work queue.
    pthread_mutex_t* req_answer_mutex;              // Mutex for accessing the request answer.
    pthread_cond_t* busy_cond;                      // Condition variable for being busy.
    pthread_cond_t* queue_cond;                     // Condition variable for queue being empty or not.
    sem_t* sync_threads_semaphore;                  // Semaphore for syncing the threads, after an answer has been found.
    void (*create_threads)(struct thread_pool*);    // Method for creating the threads.
} thread_pool_t;

void* work_function(void *pool);
void create_threads(struct thread_pool* pool);
#endif