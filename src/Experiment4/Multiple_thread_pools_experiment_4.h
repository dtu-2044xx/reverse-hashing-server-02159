#ifndef MULTIPLEPOOLS
#define MULTIPLEPOOLS
#include <pthread.h>
#include "../priority-queue.h"
#include "../threadpool.h"
#include "../fifo-queue.h"

#define THREAD_POOL_SIZE_BIG 16
#define THREAD_POOL_SIZE_MED 8
#define BIG_POOL_SPLIT (THREAD_POOL_SIZE_BIG*10)
#define MED_POOL_SPLIT (THREAD_POOL_SIZE_MED*10)

pthread_mutex_t event_mutex;

pthread_cond_t busy_cond;// Shared by event and all threadpools.

// Big thread pool:
thread_pool_t test_pool;
fifo_q test_queue;
pthread_mutex_t work_queue_mutex;
pthread_mutex_t req_answer_mutex;
pthread_cond_t queue_cond;
sem_t sync_threads_semaphore_big;

// Medium thread pool:
thread_pool_t test_pool_2;
fifo_q test_queue_2;
pthread_mutex_t work_queue_mutex_2;
pthread_mutex_t req_answer_mutex_2;
pthread_cond_t queue_cond_2;
sem_t sync_threads_semaphore_med;

void initialize_thread_pools();
void* solveSHA();
#endif