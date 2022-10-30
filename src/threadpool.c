#include "fifo-queue.h"
#include "threadpool.h"
#include "bruteforce.h"
#include "tcp-connection.h"

void* work_function(void* pool) {
    while (1) {
        thread_pool_t* pool_v = (thread_pool_t*) pool;
        printf("[THREAD] Tries to lock\n");
        pthread_mutex_lock(pool_v->work_queue_mutex);
        printf("[THREAD] Locked now waiting\n");
        while (pool_v->work_queue->len == 0) {pthread_cond_wait(pool_v->queue_cond, pool_v->work_queue_mutex);}
        printf("[THREAD] Woken up\n");
        printf("[THREAD] Length of queue before pop: %d\n", pool_v->work_queue->len);
        struct node req_part = pool_v->work_queue->pop(pool_v->work_queue);
        printf("[THREAD] Length of queue after pop: %d\n", pool_v->work_queue->len);
        printf("[THREAD] About to unlock\n");
        pthread_mutex_unlock(pool_v->work_queue_mutex);
        printf("[THREAD] Start: %ld, End: %ld, ptr = %p\n", req_part.start, req_part.end, &req_part.start);
        printf("[THREAD] Before bruteforce answer = %p\n", pool_v->req_answer);
        uint64_t* bruteforce_return = bruteforce(req_part.hash, req_part.start, req_part.end, pool_v->req_answer, pool_v->req_answer_mutex);
        if (bruteforce_return != NULL) {
            pthread_mutex_lock(pool_v->req_answer_mutex);
            pool_v->req_answer = bruteforce_return;
            printf("THREAD answer = %p, socket = %d\n", pool_v->req_answer, req_part.socket);
            send_response(*pool_v->req_answer,req_part.socket);
            free(pool_v->req_answer);
            pool_v->req_answer = NULL;
            pthread_mutex_unlock(pool_v->req_answer_mutex);
            *pool_v->is_busy = 0;
            pthread_cond_signal(pool_v->busy_cond);
        }
    }
}

void create_threads(struct thread_pool* pool) {
    printf("Creating threads\n");
    pool->thread_pool = malloc(pool->thread_amount*sizeof(pthread_t));
    for (int i=0; i<pool->thread_amount; i++) {
        printf("Trying to insert thread\n");
        pthread_create(pool->thread_pool+i, NULL, work_function, (void*) pool);
        printf("Inserted thread\n");
    }
}