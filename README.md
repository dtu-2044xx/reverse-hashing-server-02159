# General structure of our project
We have split our project into smaller tasks. The milestone implementation waas done by splitting the design and implementation among the group. 
## tcp-connection 
    Tasked with handling communication, functions for recieving and sending information can be found here.
## bruteforce
    Functions for solving a reverse-SHA task. 
## event-handler
    Handles inner communication such as taking items from qeue, splitting into smaller tasks, ect.
## priority.queue & fifo-queue
    Queues for tasks currently not assigned by event-handler
## parse-request
    Handles the preproccess of network packages into a struct used in the rest of our server
## solutions
    Hold already solved solutions and lookup function to search this list.

# Milestone
Before the experiments began, we benchmarked our milestone on the OS-challenge server.
in our benchmark, we have implemented the following
 - LinkedList queue
 - Linked list lookup table
 - A simple multithreading, where each SHA is proccessed on it's own thread.

Our results on the DTU server was 
46912712,49209078,50843354,51029900,49505678,49152505,50004891,49429497,47067762,49350624
average : 49.250.600

# Experiment 1 - Splitting each task into small bits, solving one SHA at a time (S204436)
## Motivation
The milestone solves the multithreading by creating a new thread for each new task. These are not prioritized in any way and only we only utilize the number of threads equal to the amount of tasks.
We want to test if running each task on all threads, and only running the next task when the first one is done will improve the overall performance of the system. We expect this will improve the time per task when there are few tasks in the queue. 
The queue will also be utilized and will order the tasks by priority.

## Setup
We create a thread pool of size `#MAXTHREADS` (found in messages.h). While there are tasks in the queue, we remove the highest priority task, split it into chunks of size `#SEARCH_INTERVAL` and give them to workers. the event-handler (main thread) and workers communicate with flags to show if they are ready for a new task. Critical parts are protected by semaphores. When a solution is found or we get to the end of the interval, the main thread stops working on the current task, and fetches the next task from the queue. Workers currently working are not halted but continue the current search.

## Result
DTU result’s: 18.390.134,19.332.084,18.465.572,18.296.565
DTU average: 18.621.089 
Reduction: (1-(18.621.089/49.250.600)) *100%= 62.19% 

## Conclusion
We get a significant speedup compared to the milestone. This is most likely due to the fact, that we utilize all the processing power of the system from task one, compared to the milestone which only use one thread per task. 
A side effect of our queue used in this solution is the stalling of low priority tasks if the queue keeps getting high priority tasks. 


# Experiment 2, Mutex vs semaphores -Harald (S204436)
## Motivation
In the previous experiment we almost exclusively use semaphores to control critical regions. Experiment 2 tests if we can get a speedup by changing semaphores to mutexes, wherever possible.

# Setup
In the eventhandler, we change all semaphores controlling worker threads to mutexes. 
If we assume the average task result is found around 15.000.000 and each task solves 25.000 solutions, we can calculate the total use of semaphores as:

1000 tasks*15.000.000 solves/task* (1/25.000)  semaphores/solves  = 600.000 semaphores

This is a minor experiment and is tested locally on my pc and compared to experiment 1.
### local specs 
- amd 4600h laptop processor 6 cores 12 threads
- 32 GB ram
- #MAXTHREADS =16 
- #SEARCH_INTERVAL = 25000

# Result 
### Experiment 1 local results
results: 8737876,8154490,10376554,9709407,8318860,10403447,8278587,10157043,7976068,8648327
average: 9.076.066
### Experiment 2 local results
results: 8483557,8037687,9231914,8934055,8011024,8585880,10016737,8906946,8510850,9072290,9023117,8736392,8837655,9419376
Average: 8.843.391

## Conclusion
Individual results fluctiate a bit, and 10+ test are run and an average is calculated to even out the result.
The fluctuations are most likely due to other processes running in the background. 
The experiment run locally show a minor speed increase and we expect this would also be shown if copied to the DTU-server. 

# Experiment 3, Busy waiting’s influence on performance -Harald (S204436)
## Motivation
In our Experiment 1&2 the event-handler looks for workers, that are ready for a new task. 
As there are no way of knowing if any are awailable, the event-handler is busy waiting, which slow down the program.
This experiment is measuring the reduction in runtime, when busy waiting is replaced with a semaphore lock.

## Setup
In the function `solveSHAMultithreadedSmallPackets()` the while loop was running constantly. In experiment 3 we introduce  a semaphoreawailable_threads that count the number of workers awaiable. If no worker are ready, the event-handler locks and waits for a worker to wake it up. This is done with: 
    sem_wait(&awailable_threads); //locking if no threads are awailable
    sem_post(&awailable_threads); //put the semiphore back, so a thread can take it.
      

## Results
DTU server results:16680477,17184708,16348012
Average: 16737732
Reduction: (1-(16.737.732/18.621.089) *100%=10.1 %

local results: 3.389.422, 3.342.682, 3.475.611,  3.489.834, 3.392.594 
Local average: 3.418.029
## Conclusion
Both the results from the DTU server and the local results, show a significant speedup when busy waiting is handled with a semaphore. 


# Experiment 4 and 6 (s204490) (WIP)
## Motivation
Considering that not all request are equal in that some are more important than others. It seems reasonable to allocate more ressources to bruteforce a request with higher *urgency* than one with a lower one. This could be done by utilizing thread pools, a collection of threads that run the same work function. By creating 2-3 thread pools, of different sizes, they could each be responsible for certain intervals of urgency. A large pool would handle high urgency while a small pool would handle low urgency. This should ensure that high urgency request has more threads working on it, which should mean faster bruteforcing, and thereby sending a result back faster. The major challenge would be to implement a thread pool interface, since the `pthread` library does not have a standard implementation for it. Another challenge is to determine the sizes and how to dedicate a pool to an urgency interval.

## Setup
### Experiment 4
Since C does not support classes like C++ or Java does, I had to use the similiar notion of `struct`s. I've created three: `fifo_queue`, `fifo_node` and `thread_pool`. The first represents a standard FIFO queue with push and pop operations. The second represents an element in said queue. Lastly the third represents the thread pool itself. A `thread_pool` contains a `fifo_queue` that the event thread pushes request-partitions to. A request-partition is a copy of a request, where the start and end is different, but inside the original's interval. The event handler splits a request into 10*Thread_pool_size partitions. Originally they were just split into Thread_pool_size partition, but after getting some very high scores it was changeds. Splitting into 10 times the thread count raises the guarantee that every thread has at least 10 partitions to go through. If every thread got one partition each, one could be done and then just wait until the others are too, but by having more partitions than threads, a thread could work on another partition when it is done.

One of the members in the `thread_pool` is an array of `pthread_t`. They all run the same work function where they wait while the pool's queue is empty, until it is not they pop a request-partition and bruteforce it. Since there is always one answer only one of the threads will find it, and it is responsible for sending the answer to the client, as well as emptying the queue of partitions that were not worked on, but does not contain the answer. The other threads will see that an answer has been found and waits for the answer to be sent, afterwards they go back to checking the queue.

There was a lot of concurrency issues that had to be solved. By utilizing mutex' and condition variables it was possible to make sure that only one thread in a pool pop from the queue, thread pools would wait with popping until the event handler has pushed partition to its queue and reading and writing to the pools `answer` member.

### Experiment 6
Experiment 6 is a relativly small mutation of experiment 4. The difference is that the threads in the pool are synchronized properly when an answer is found. Before they just checked if the shared variable containing a request's answer is null or not. If it was then it had not been found and they keep bruteforcing, if it is not then some other thread found the answer and they stop bruteforcing. But the thread that found the answer would also need to set the variable back to null after sending it to the client, indicating the next request's answer has not been found. Without proper synchronization a thread could miss the window where the answer variable was not null and then keep bruteforcing, even though the answer has been sent. The synchronization was done by using semaphore, since they work as an atomic counter. When as answer has been found the relevant thread sets the answer to a not null value and after sending it to the client it calls the semaphores wait function thread_pool_size-1 times, one for each thread excluding itself. The other threads sees that the answer has been found stops their bruteforce, and then calls the semaphore's post function one time each. No threads can miss the answer since they all have to see it before the thread, that found the answer, can reset the variable back to null. 

Another possible improvement the thread pool experiment could have gotten was allowing the event handler to keep pushing to a pool's queue, despite it being busy with a request. It it always known how many partitions a request consists of, so an atomic counter (e.g. a semaphore) could be used to keep track of how many times a queue has been popped, since starting on a new request. The counter would ensure that a thread would not pop a partition that did not belong to the current request, also it would help popping the remaining partitions after an answer has been found. This was in the end not implemented since at the point the idea came to mind, the experiments' scores indicated that it was not going to be a part of our final solution. Therefore little was to gain from implementing this possible improvement.

### Client configuaration
The majority of the tests were using the continuous feedback configuration.
Later another configuration was used that was identical except for the `PRIO_LAMBDA` variable being changd to `0.09`. This was to get a more even distribution of priorites. This configuration was only used with experiment 6.

### Urgency check
This feature ended up being difficult to implement. It is supposed to determine what request can go into what thread pool. However it creates two major problems: one is that it works best if the priority distribution, of all requests received, are as even as possible. Two is that if one request is inserted into a pool, and the next request in line needs to go into the same pool, then the event handler becomes stuck waiting for that pool to finish. This increases the latency for all requests in the priority queue, and that if another pool is done it can not get any new work. This could possibly have been fixed by giving the event handler the ability to push to a pool's queue, while it is busy, but this was not implemented as explained in experiment 6.
These problems meant that not all threads were always working, which is a very inefficient use of ressources.

## Results (Exp. 4)
This experiment was runned once on the continuous feedback VM, and the result was:

| Git hash                                 | Score       |
| ---------------------------------------- | ----------- |
| 0dc691c37cb49f29aa7f0ed6afed26a87b819e3b | 120.952.659 |

There was no urgency check and the pool sizes were: big = 8 and medium = 4. 
The score was significantly higher than the milestone, around four times higher. In attempt to remedy this experiment 6 was conceived and used. The purpose of experiment 6 has been explained earlier.

## Results (Exp. 6)

Experiment 6 was runned multiple times on the feedback VM, below is a tablee that shows the different score and the percentwise difference. The last column explains was done different in the run, compared to the one before.

| Git hash                                 | Score     | % compared to previous   | Difference                                                                           |
| ---------------------------------------- | ----------| ------------------------ | ------------------------------------------------------------------------------------ |
| b97e0fee5858dee9c63613e9419c723a6eb07f9f | 287332592 | 0%                       | Thread sync with semaphoes, big pool size = 8, medium pool size = 4                  |
| 9ed4b97b849fa38fabd990d685c6394d17184a67 | 173121752 | 39.75%                   | Big pool size = 4, medium pool size = 2                                              |
| 82df253c43a5c4e83991497caea3b3ed7bffd23c | 237288273 | -37.06%                  | Big pool size = 32, medium pool size = 16, lookup table is utilized                  |
| 4e145165060c4c76123937c0e23c3d01bcc95185 | 165823591 | 30.12%                   | Removed urgency check so that all threads are working                                |
| 6d9ab222c0224c6001e4056bd1caeade82c5d903 | 64932526  | 60.84%                   | Big pool size = 16, medium pool size = 8, request split into 10*pool_size partitions |
| ef695762c4109d8c84dfcc36d1564caf65aad82f | 62472193  | 3.79%                    | Big pool size = 24, medium pool size = 16, small pool size = 8 (Added third pool)    |
| 06f58a56b0dcba22e97945c19169970ee5082b5b | 64331494  | -2.98%                   | Big pool size = 32, medium pool size = 24, small pool size = 16                      |

At first urgency was used to divide the requests in a specific pool, but after removing this the score improved significantly. This is due to giving a request to the next available pool, which meant they were all working at all times. Another big improvement came from splitting the request into many more partitions than threads available. This helped ensure that all threads were working at all times. The last improvement came from increasing the pool sizes and adding a third pool. The lowest score came from having the smallest pool with the size of 8 (half of the logical cores the feedback VM had), medium at 16 (matches VM's logical core count) and big at 24 (1.5 times the VM's logical core count). 

## Conclusion
In conclusion the thread pool experiments seems to indicate that it is slower to utilize pools to work on multiple requests, rather than just using all possible threads on bruteforcing a single request. I.e. it seems to be faster to only work on one request at a time, rather than one multiple. The reason seems that a lot of time is used on handling the concurrency of the pools, i.e. locking and unlocking mutexes and waiting for signals. Some time also has to be used on pushing and popping onto the different queues, which in my implmentation also invovles allocating and freeing memory on the heap. While improvements could still have been made, such as allowing the event handler to push to a busy pool's queue, it did not seem worth it to implement it since other experiments seemed more viable to be a part of the final solution.

# Final 

## Motivation
From all our experiments, we want to implement the best performing server possible. 
## Setup
We found that experiment3 gave us the best baseline for the final implementation.
We also 