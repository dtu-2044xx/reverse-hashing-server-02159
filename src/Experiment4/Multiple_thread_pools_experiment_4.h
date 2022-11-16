#ifndef MULTIPLEPOOLS
#define MULTIPLEPOOLS
#include <pthread.h>
#include "../priority-queue.h"
#include "../threadpool.h"
#include "../fifo-queue.h"

#define BIG_THREAD_POOL_SIZE 32
#define MED_THREAD_POOL_SIZE 24
#define SML_THREAD_POOL_SIZE 16
#define BIG_POOL_SPLIT (BIG_THREAD_POOL_SIZE*10)
#define MED_POOL_SPLIT (MED_THREAD_POOL_SIZE*10)
#define SML_POOL_SPLIT (SML_THREAD_POOL_SIZE*10)

pthread_mutex_t event_mutex;

pthread_cond_t busy_cond;// Shared by event and all threadpools.

// Big thread pool:
thread_pool_t big_pool;
fifo_q big_queue;
pthread_mutex_t big_work_queue_mutex;
pthread_mutex_t big_req_answer_mutex;
pthread_cond_t big_queue_cond;
sem_t big_sync_threads_semaphore;

#if (POOLS > 1)
// Medium thread pool:
thread_pool_t med_pool;
fifo_q med_queue;
pthread_mutex_t med_work_queue_mutex;
pthread_mutex_t med_req_answer_mutex;
pthread_cond_t med_queue_cond;
sem_t med_sync_threads_semaphore;
#endif
#if (POOLS > 2)
// Small thread pool:
thread_pool_t sml_pool;
fifo_q sml_queue;
pthread_mutex_t sml_work_queue_mutex;
pthread_mutex_t sml_req_answer_mutex;
pthread_cond_t sml_queue_cond;
sem_t sml_sync_threads_semaphore;
#endif

void initialize_thread_pools();
void* solveSHA();
#endif