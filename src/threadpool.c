#include "messages.h"
#if (EXPERIMENT == 4 || EXPERIMENT == 6)
#include "fifo-queue.h"
#include "threadpool.h"
#include "bruteforce.h"
#include "tcp-connection.h"
#include "solutions.h"

void* work_function(void* pool) {
    struct node req_part;
    while (1) {                                                                 // Thread should never die.
        thread_pool_t* pool_v = (thread_pool_t*) pool;                          // Cast the pool argument to a pool pointer.
        pthread_mutex_lock(pool_v->work_queue_mutex);                           // Try to lock the work queue.
        while (pool_v->work_queue->len == 0) {                                  // Check if there is work in the queue.
            pthread_cond_wait(pool_v->queue_cond, pool_v->work_queue_mutex);    // Wait until signaled, then lock the queue again.
        }
        req_part = pool_v->work_queue->pop(pool_v->work_queue);                 //Save the popped request partition in a local variable.
        pthread_mutex_unlock(pool_v->work_queue_mutex);                         // Unlock the work queue.
        pthread_cond_signal(pool_v->queue_cond);                                // Signal the other threads still waiting.
        uint64_t* bruteforce_return = bruteforce(req_part.hash, req_part.start, 
                    req_part.end, pool_v->req_answer, pool_v->req_answer_mutex);// Start the bruteforce
        if (bruteforce_return != NULL) {                                        // Determine if this thread found the answer.
            pthread_mutex_lock(pool_v->work_queue_mutex);                       // Lock the queue.
            pthread_mutex_lock(pool_v->req_answer_mutex);                       // Lock the pool shared answer variable.
            pool_v->req_answer = bruteforce_return;                             // Save the answer, other threads can also read this.
            pthread_mutex_unlock(pool_v->req_answer_mutex);                     // Unlock the answer, so other threads can stop.
            pushSolution(req_part.hash, *pool_v->req_answer);
            send_response(*pool_v->req_answer,req_part.socket);                 // Send the answer back to the client.
            #if (EXPERIMENT == 6)
            for (int i=0; i<pool_v->thread_amount-1; i++) {
                sem_wait(pool_v->sync_threads_semaphore);                       // Waits for all other threads to be in a waiting state.
            }
            #if (POOLTEST)
                printf("[THREAD %ld] Done syncing\n", pthread_self());
            #endif
            #endif
            pthread_mutex_lock(pool_v->req_answer_mutex);                       // Lock the answer again.
            free(pool_v->req_answer);                                           // Free the answer variable.
            pool_v->req_answer = NULL;                                          // Make it a null pointer.
            pthread_mutex_unlock(pool_v->req_answer_mutex);                     // Unlock the answer.
            *pool_v->is_busy = 0;                                               // Indicate that the pool is no longer busy.
            #if (POOLTEST)
                printf("[THREAD %ld] Pool is done = %d\n", pthread_self(), *pool_v->is_busy);
            #endif
            while (pool_v->work_queue->len != 0) {                              // Ensure the queue is empty, before getting next request.
                pool_v->work_queue->pop(pool_v->work_queue);                    // Pop queue until empty.
            }
            pthread_mutex_unlock(pool_v->work_queue_mutex);                     // Unlock the queue.
            pthread_cond_signal(pool_v->busy_cond);                             // Signal event-handler that the pool is no longer busy.
        #if (EXPERIMENT == 6)
        } else {sem_post(pool_v->sync_threads_semaphore);                       // Indicate thread is going to wait.
        #if (POOLTEST)
            printf("[THREAD %ld]Posted to sync\n", pthread_self());
        #endif
        #endif
        }
    }
}

void create_threads(struct thread_pool* pool) {
    pool->thread_pool = malloc(pool->thread_amount*sizeof(pthread_t));  // Allocate space for desired amount of threads.
    for (int i=0; i<pool->thread_amount; i++) {                         // Create all the threads.
        pthread_create(pool->thread_pool+i, NULL, work_function, (void*) pool);
    }
}
#endif