# General structure of our project
## Folders and files
We have split our project into smaller tasks. The milestone implementation was done by splitting the design and implementation among the group. All of our source code is in the folder `/src` and each major component got their own `*c` and `*h` file in order to make sure that e.g. changing something in our TCP socket related code, did not affect our bruteforce algorithm. This also allowed us to get our `Makefile` to compile object files for each component.  Which means that if we change something in one file, only that file needs to be recompiled and then linked with the already exsisting object files for the other components. All object files are stored in `/obj`.
Our experiments got their own folder, with a source code file containing the necesary code for the experiment. In the `messages.h` we've defined some constants for changing what code should be compiled. One of them is the `EXPERIMENT` constant that determines which experiment is compiled. 1 is experiment 1, 2 is experiment 2 and so on. 0 is our milestone and 99 is our final solution. In `event-handler.c` the chosen experiment source code is included.
## Major components
### tcp-connection 
Tasked with handling communication via TCP sockets. All functions related to recieving and sending information between the server and client can be found here.

### parse-request

Takes the raw data from the client and parses it into a struct that the rest of our program works with. Calculates an urgency for the request by dividing its interval with its priority. This means that the lowest urgencies are most important, and this was introduced in case two requests would have intervals of different size but same priority. 

### solutions
Saves already solved solutions in a list and gives a lookup function to search within said list.

### priority-queue

Used to store received requests that are not getting solved yet. Implemented using a linked list, inserting elements after urgency, as explained above in *parse-request*.
### bruteforce
Contains the bruteforce algorithm. It contains three different versions, depending on what experiment is being ran. The actual bruteforce part is the same for all of them, trying every possible answer until the right one is found.
### event-handler
Handles parsed requests. It takes request from our priority queue and makes sure it is bruteforced. How it does this is different depending of what version is running.
### Working process
We've used GitLab for both version control and project management. By using GitLab issues we could see what we wanted to work on, and who was working on what. We created a branch for each experiment so that we had our own code environment to work within.

# Milestone
Before the experiments began, we benchmarked our milestone on the OS-challenge server.
in our benchmark, we have implemented the following
 - LinkedList queue
 - Linked list lookup table
 - A simple multithreading, where each SHA is proccessed on it's own thread.

Our results on the DTU server was 

| Git hash                                 | Score    |
| ---------------------------------------- | -------- |
| 9303c4d7352d8b2e3b984005383600f6c609d55f | 46912712 |
| 9303c4d7352d8b2e3b984005383600f6c609d55f | 49209078 | 
| 582e0c58789771ef6d543a6a8828609bda25ed63 | 50843354 |
| 582e0c58789771ef6d543a6a8828609bda25ed63 | 51029900 |
| 582e0c58789771ef6d543a6a8828609bda25ed63 | 49505678 | 
| 582e0c58789771ef6d543a6a8828609bda25ed63 | 49152505 |
| 582e0c58789771ef6d543a6a8828609bda25ed63 | 50004891 | 
| 582e0c58789771ef6d543a6a8828609bda25ed63 | 49429497 |
| 582e0c58789771ef6d543a6a8828609bda25ed63 | 47067762 |
| 582e0c58789771ef6d543a6a8828609bda25ed63 | 49350624 |

Average : 49.250.600

# Experiment 1 - Splitting each request into small bits, solving one SHA at a time (S204436)
## Motivation
The milestone solves the multithreading by creating a new thread for each new request. These are not prioritized in any way and we only utilize the number of threads equal to the amount of requests.
We want to test if running each request on all threads, and only running the next request when the first one is done will improve the overall performance of the system. We expect this will improve the time per request when there are few requests in the queue. 
The queue will also be utilized and will order the requests by priority.

## Setup
We create a thread pool of size `#MAXTHREADS` (found in messages.h). While there are requests in the queue, we remove the highest priority request, split it into chunks of size `#SEARCH_INTERVAL` and give them to workers. Workers communicate with the event-handler (main thread) using flags to show if they are ready for a new task. Critical parts are protected by semaphores. When a solution is found or we get to the end of the interval, the main thread stops working on the current request, and fetches the next request from the queue. Workers currently working are not halted but continue the current search. 

## Result
This experiment was runned on the continuous feedback VM, and the result was:

| Git hash                                 | Score       | % reduction compared to milestone |
| ---------------------------------------- | ----------- | --------------------------------- |
| 36b552efacdb2be9d814d927028803602e4e5d2c | 18.390.134  |   62.66 %                         |
| ---------------------------------------- | ----------- | --------------------------------- |
| e6f02935c5394dbf0a5bf7ae662b7ae0b5d712c4 | 19.332.084  |   60.75 %                         |
| ---------------------------------------- | ----------- | --------------------------------- |
| a25063445783061980db46dfd684b61825a14873 | 18.465.572  |   62.51 %                         |
| ---------------------------------------- | ----------- | --------------------------------- |
| a66650e908af12d237e635abdf39dc65155d6b63 | 18.296.565  |   62.85 %                         |

Average: 18.621.089 
Average reduction: (1-(18.621.089/49.250.600)) *100%= 62.19% 

## Conclusion
We get a significant speedup compared to the milestone. This is due to the fact, that we utilize all the processing power of the system from request one, compared to the milestone which only use one thread per request. 
A side effect of our queue used in this solution is the stalling of low priority requests if the queue keeps getting high priority requests as the high priority requests are pushed to the front of the queue.


# Experiment 2, Mutex vs semaphores  (S204436)
## Motivation
In the previous experiment we almost exclusively use semaphores to control critical regions. Experiment 2 tests if we can get a speedup by changing semaphores to mutexes, wherever possible.

# Setup
In the eventhandler, we change all semaphores controlling worker threads to mutexes. 
If we assume the average request result is found around 15.000.000 and each task handed to a worker solves 25.000 solutions, we can calculate the total use of semaphores as:

1000 requests*15.000.000 solves/requests* (1/25.000)  tasks/solves* 1(lock-unlock semaphores)/tast  = 600.000 (lock-unlock semaphores)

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

# Experiment 3, Busy waiting’s influence on performance (S204436)
## Motivation
In our Experiment 1&2 the event-handler looks for workers, that are ready for a new task. 
As there are no way of knowing if any are available, the event-handler is busy waiting, which slow down the program.
This experiment is measuring the reduction in runtime, when busy waiting is replaced with a semaphore lock.

## Setup
In the function `solveSHAMultithreadedSmallPackets()` the while loop was running constantly. In experiment 3 we introduce  a semaphore, "awailable_threads" that count the number of workers available. If no worker are ready, the event-handler locks and waits for a worker to wake it up. This is done with: 
    sem_wait(&awailable_threads); //locking if no threads are available
    sem_post(&awailable_threads); //put the semiphore back, so a thread can take it.
When a worker is started, it run sem_wait and when the worker is done, it run sem_post

## Results
DTU server results:16680477,17184708,16348012

| Git hash                                 | Score       | % reduction compared to Experiment 1 |
| ---------------------------------------- | ----------- | ------------------------------------- |
| 6e87a31e38c4cb67cf52fbf0d0522f0a9daac6fa | 16680477    |   10.42 %                             |
| ---------------------------------------- | ----------- | ------------------------------------- |
| 37f568e44be6fe8d4fbcae01f31c75f66a84fe31 | 17184708    |   7.71  %                             |
| ---------------------------------------- | ----------- | ------------------------------------- |
| 9af7cc7526c46e71ad96a109f71f67e2c58f4347 | 16348012    |   12,21 %                             |
| ---------------------------------------- | ----------- | ------------------------------------- |

Average: 16737732
Reduction: (1-(16.737.732/18.621.089) *100%=10.1 %

local results: 3.389.422, 3.342.682, 3.475.611,  3.489.834, 3.392.594 
Local average: 3.418.029
## Conclusion
Both the results from the DTU server and the local results, show a significant speedup when busy waiting is handled with a semaphore. 


# Experiment 4 and 6 (s204490)
## Motivation
Considering that not all request are equal in that some are more important than others. It seems reasonable to allocate more ressources to bruteforce a request with higher *urgency* than one with a lower one. This could be done by utilizing thread pools, a collection of threads that run the same work function. By creating 2-3 thread pools, of different sizes, they could each be responsible for certain intervals of urgency. A large pool would handle high urgency while a small pool would handle low urgency. This should ensure that high urgency request has more threads working on it, which should mean faster bruteforcing, and thereby sending a result back faster. The major challenge would be to implement a thread pool interface, since the `pthread` library does not have a standard implementation for it. Another challenge is to determine the sizes and how to dedicate a pool to an urgency interval.

## Setup
### Experiment 4
Since C does not support classes like C++ or Java does, The similiar notion of `struct`s was used instead. Three was created: `fifo_queue`, `fifo_node` and `thread_pool`. The first represents a standard FIFO queue with push and pop operations. The second represents an element in said queue. Lastly the third represents the thread pool itself. A `thread_pool` contains a `fifo_queue` that the event thread pushes request-partitions to. A request-partition is a copy of a request, where the start and end variables are different, but still inside the original's interval. The event handler splits a request into 10*Thread_pool_size partitions. Originally they were just split into Thread_pool_size partition, but after getting some very high scores it was changed. Splitting into 10 times the thread count raises the guarantee that every thread has at least 10 partitions to go through. If every thread got one partition each, one could be done and then just wait until the others are too, but by having more partitions than threads, all threads would more likely than not have something to do.

One of the members in the `thread_pool` is an array of `pthread_t` elements. They all run the same work function where they wait while the pool's queue is empty, until it is not they pop a request-partition and bruteforce it. Since there is always one answer only one of the threads will find it, and it is responsible for sending the answer to the client, as well as emptying the queue of partitions that were not worked on. The other threads might see that an answer has been found and if they do they go back to checking the queue. The reason they only *might* see the answer will be explained further in experiment 6.

There was a lot of concurrency issues that had to be solved. By utilizing mutex' and condition variables it was possible to make sure that only one thread in a pool pop from the queue, thread pools would wait with popping until the event handler has pushed partition to its queue and indicating if a pool is busy with bruteforcing a request.

### Experiment 6
Experiment 6 is a relativly small mutation of experiment 4. The difference is that the threads in the pool are synchronized properly when an answer is found. Before they just checked if the shared variable containing a request's answer is null or not. If it was then it had not been found and they keep bruteforcing, if it is not then some other thread found the answer and they stop bruteforcing. But the thread that found the answer would also need to set the variable back to null after sending it to the client, indicating the next request's answer has not been found. Without proper synchronization a thread could miss the window where the answer variable was not null and then keep bruteforcing, even though the answer has been found. The synchronization was done by using a semaphore, since they work as an atomic counter. When as answer has been found the relevant thread sets the answer to a not null value and after sending it to the client it calls the semaphore's wait function thread_pool_size-1 times, one for each thread in the pool excluding itself. The other threads sees that the answer has been found and stops their bruteforcing, and then calls the semaphore's post function one time each. No threads can miss the answer since they all have to see it before the thread, that found the answer, can reset the variable back to null. 

### Urgency check
This feature ended up being difficult to implement. It is supposed to determine what request can go into what thread pool. However it creates two major problems: one is that it works best if the priority distribution, of all requests received, are as even as possible. Two is that if one request is inserted into a pool, and the next request in line needs to go into the same pool, then the event handler becomes stuck waiting for that pool to finish. This increases the latency for all requests in the priority queue, and that if another pool is done it can not get any new work. This could possibly have been fixed by giving the event handler the ability to push to a pool's queue, while it is busy, but this was not implemented as explained in experiment 6.
These problems meant that not all threads were always working, which is a very inefficient use of ressources.

### Another possible improvement
Another possible improvement the thread pool experiment could have gotten was allowing the event handler to keep pushing to a pool's queue, despite it being busy with a request. It it always known how many partitions a request consists of, so an atomic counter (e.g. a semaphore) could be used to keep track of how many times a queue has been popped, since starting on a new request. The counter would ensure that a thread would not pop a partition that did not belong to the current request, also it would help popping the remaining partitions after an answer has been found. This was in the end not implemented since at the point the idea came to mind, the experiments' scores indicated that it was not going to be a part of our final solution. Therefore the project had little to gain from implementing this possible improvement.

### Client configuaration
The majority of the tests were using the continuous feedback configuration.
Later another configuration was used that was identical except for the `PRIO_LAMBDA` variable being changd to `0.09`. This was to get a more even distribution of priorites. This configuration was only used with experiment 6. This was executed on the given Vagrant VM, set to 4 cores. The PC's CPU had 4 cores with 2 threads each and has 16 GB of RAM.

## Results (Exp. 4)
This experiment was runned once on the continuous feedback VM, and the result was:

| Git hash                                 | Score       | % compared to milestone |
| ---------------------------------------- | ----------- | ----------------------- |
| 0dc691c37cb49f29aa7f0ed6afed26a87b819e3b | 120.952.659 | -145.59%                |

There was no urgency check and the pool sizes were: big = 8 and medium = 4. 
The score was significantly higher than the milestone, nearly 1.5 times higher. In attempt to remedy this experiment 6 was conceived and used. The purpose of experiment 6 has been explained earlier.

## Results (Exp. 6)

### Continuous feedback VM
Experiment 6 was runned multiple times on the feedback VM, below is a table that shows the different score and the percentwise difference. The last column explains what was done different in the run, compared to the one before.

| Git hash                                 | Score     | % reduction compared to above | Implementation difference                                                            | % compared to milestone |
| ---------------------------------------- | ----------| ----------------------------- | ------------------------------------------------------------------------------------ | ----------------------- |
| b97e0fee5858dee9c63613e9419c723a6eb07f9f | 287332592 | 0%                            | Thread sync with semaphoes, big pool size = 8, medium pool size = 4                  | -483.41%                |
| 9ed4b97b849fa38fabd990d685c6394d17184a67 | 173121752 | 39.75%                        | Big pool size = 4, medium pool size = 2                                              | -251.51%                |
| 82df253c43a5c4e83991497caea3b3ed7bffd23c | 237288273 | -37.06%                       | Big pool size = 32, medium pool size = 16, lookup table is utilized                  | -381.80%                |
| 4e145165060c4c76123937c0e23c3d01bcc95185 | 165823591 | 30.12%                        | Removed urgency check so that all threads are working                                | -236.69%                |
| 6d9ab222c0224c6001e4056bd1caeade82c5d903 | 64932526  | 60.84%                        | Big pool size = 16, medium pool size = 8, request split into 10\*pool_size partitions| -31.84%                 |
| ef695762c4109d8c84dfcc36d1564caf65aad82f | 62472193  | 3.79%                         | Big pool size = 24, medium pool size = 16, small pool size = 8 (Added third pool)    | -26.85%                 |
| 06f58a56b0dcba22e97945c19169970ee5082b5b | 64331494  | -2.98%                        | Big pool size = 32, medium pool size = 24, small pool size = 16                      | -30.62%                 |

At first urgency was used to divide the requests in a specific pool, but after removing this the score improved significantly. This is due to giving a request to the next available pool, which meant they were all working at all times. Another big improvement came from splitting the request into many more partitions than threads available. This helped ensure that all threads were working at all times. The last improvement came from increasing the pool sizes and adding a third pool. The lowest score came from having the smallest pool with the size of 8 (half of the logical cores the feedback VM had), medium at 16 (matches VM's logical core count) and big at 24 (1.5 times the VM's logical core count).
It can be seen that at best the thread pool experiment is about 1/4 times slower than our milestone.

### Local results
While the experiment ended up failing (in terms of being worthy for the final solution) on the continuous feedback VM, there is something important to consider. The urgency check part of the experiment did not get to be used efficiently with the client configuration of the VM. Therefore `PRIO_LAMBDA` was changed to 0.09, in attempt of getting a more even distribution of priorities.

The continuos feedback distributed like this:
    Prio stats: 79 17 3 1 0 0 0 0 0 0 0 0 0 0 0 0
While with the lower lambda value it became:
    Prio stats: 10 7 4 9 7 8 5 4 6 3 2 3 6 1 3 22

This was supposedly a more ideal situation for the experiment and gave the following result:

| No urgency check | With urgency check   | Milestone   |
| ---------------- | -------------------- | ----------- |
| 321.625.153      | 972.423.043          | 491.207.239 |

These are results are quite interesting. With no urgency check, which means that a request gets the next available pool, it got the lowest score, with milestone not that far behing, while urgency check was three times slower. The reason seems to be twofold: one is that the event-handler waits until the neccesarry pool is not busy, same argument as described in the VM results. Two is that the urgency intervals might need to be different. However at the point the test was executed it was clear that the experiment would not be a part of the final solution, so the project had little to gain from improving this.

## Conclusion
In conclusion the thread pool experiments seems to indicate that it is slower to utilize pools to work on multiple requests, rather than just using all possible threads on bruteforcing a single request. I.e. it seems to be faster to only work on one request at a time, rather than one multiple. The reason seems that a lot of time is used on handling the concurrency of the pools, i.e. locking and unlocking mutexes and waiting for signals. Some time also has to be used on pushing and popping onto the different queues, which in my implmentation also invovles allocating and freeing memory on the heap. While improvements could still have been made, such as allowing the event handler to push to a busy pool's queue, it did not seem worth it to implement it since other experiments seemed more viable to be a part of the final solution.

# Experiment 5 and 7 - Split request into threads - s204484

## Definition and Motivation

In the milestone implementation, every time a request is received, a new thread solving this request is created with no upper limit for the amount of threads at existing at a certain time. This is done regardless of the priority of the request, despite the fact that we already have priority queue meant to sort the requests, which currently is not getting used. Since each new request simply gets a new thread, there could be hundreds of requests running simultaneously providing no control over which requests gets prioritized by the scheduler. It will probably also be switching between the threads/requests without necessarily finishing any of them, getting a high score for all the requests instead of focusing on one.
To solve these problems, an alternative solution is to put every new request into the already implemented priority queue and split the most important request into several sub-requests - by splitting up the search interval - and creating multiple threads to solve this one request. This means that only one request is being worked on at any given time. This should be beneficial, since it does not help to have two requests almost solved; it would be better to have solved one already and be working on the second one. Furthermore, the most important request will be getting solved first. A request will never be put back into the priority queue, so if a new, more important request is received, the current will not be put on hold until that one is done.

In short, the new implementation takes advantage of the already implemented priority queue to solve the most important request first and only solves one request at a time, by splitting a request up into smaller intervals and solving each interval concurrently.

## Setup

A lot of the structure is the same for Experiment 5 and Experiment 7, so it will be introduced first. Afterwards, the differences between the two experiments are explained.

### Basic structure

Instead of creating a new thread for each received request, there will be a constant amount of threads working on a single request concurrently. This is achieved by having several threads running the brute-force algorithm on different intervals and one thread managing the threads doing the actual brute-force. The threads running the brute-force algorithm will be called *solver threads* and the one thread managing these *solver threads* will be called the *solve coordinator*. The *solve coordinator* should get the most important request from the priority queue, which now stores all received, unsolved requests - with the most important first. The interval of the received request is split up into sub-intervals and each sub-interval is passed to a *solver thread*. This is done by having a struct for each thread, which the *solve coordinator* have saved in an array. These structs are used for communication between a *solver thread* and the *solve coordinator*. In addition to the interval, the *solve coordinator* adds the hash they are searching for into each struct, whereafter the *solve coordinator* will wait until the answer has been found. All the *solver threads* have access to some shared variables like *answer* and *answerNotFound* through pointers in their struct. The *solver thread* finding the answer to the request, will set the variable *answerNotFound* to false and save the answer in the variable *answer* and then wake up the *solve coordinator*. The *solve coordinator* will then see that *answerNotFound* is false, and will therefore get the answer and send it. The *solve coordinator* will then try to get a new request from the priority queue. If the priority queue was not empty, it will change the structs so they fit the new request, whereafter the *solver threads* can solve this request. If it was empty, the *solve coordinator* will terminate, getting created again if a new request is received and a *solve coordinator* does not exists already.

### Experiment 5

In Experiment 5, the *solve coordinator* will create *solver threads* for a request and then cancel them again, once the answer has been found. This means that when solving a request, the *solve coordinator* will create a struct and then create a *solver thread* getting this created struct. When the *solve coordinator* wakes up after the answer to the request has been found, it will cancel all *solver threads* and then try to get a new request from the priority queue. If this succeeds, it will modify the structs and new *solver threads*. This means that when when a *solver thread* is created, it can immediately begin searching in its interval, since its struct will have been modified prior to its creation. When a thread is done with its sub-interval it can go to sleep forever, since it will be cancelled once the answer has been found. Although it is not optimal, that the *solve coordinator* will have to create the threads for request, it facilitates the concurrency, since there are times when only the *solve coordinator* is alive.

All the *solver threads* use a brute-force algorithm, which includes a for loop for going through the interval. During the original implementation of this experiment, each *solver thread* checking whether or not the answer had been found after each iteration in the for loop seemed like a waste of time, as the *solve coordinator* would cancel all the *solver threads* when the result was found. This is not the case, however, which will be shown later in the section with the results. This is probably because there are more threads than processors, so when the answer is found, although the *solve coordinator* is woken up, it might not be scheduled until later, in which time the other solver-threads are running unnecessarily. If they were to check after each iteration, they would all quickly realize that the answer had already been found and they would all go to sleep waiting to be cancelled. This would free up the processors, meaning that the *solve coordinator* would get scheduled immediately. Originally, there was not meant to be running more threads than the amount of processors, but this was changed since some threads can be sleeping would then would effectively be wasting a processor. Furthermore, the processors could be used for another process simultaneously, so this did not seem like a good thing to rely on/optimize towards. It seems better that there are plenty of *solver threads*, and then the scheduler can freely choose between them.

The version without the check in each iteration of the brute-force algorithm of whether or not another thread has found the answer has been kept and will be referred to as Experiment 5a and the one with the check will be referred to as Experiment 5b. Since Experiment 5b only has a few more characters then Experiment 5a, corresponding to a single conjunction with a dereferenced pointer it has not been given a new experiment number, and it seemed interesting to compare these, which is why Experiment 5a was kept.

### Experiment 7

Experiment 7 is pretty similar to Experiment 5, but it does not cancel each thread after each request. Instead, the *solver threads* will be running in a while true loop with a wait-statement at the top. When a *solver thread* has searched through its interval or if the request has already been solved, it will utilize this wait operation and otherwise it will run its for loop searching for the answer in its interval. This means that the *solve coordinator* does not need to create and cancel all the *solver threads* for each request, but can simply wake them up instead. If they are already searching through an interval when a new request is starting, they will be told to start over.

### Amount of *solver threads*

The question then is, what the optimal amount of solver threads is. More solver threads would mean smaller intervals that need to be brute-forced for each concurrent solver-thread, but there is also some overhead in creating the threads. Especially in Experiment 5 since all the threads are created and cancelled for each request. Many threads can also not run simultaneously, because of hardware limitations, and creating a lot of threads where only a few can run concurrently is a waste.

## Results

All values except star values have been run on the Vagrant VirtualBox. The star values are the results on the VM. The VirtualBox has been using 4 processors.

The following table shows the average score for 100 requests depending on the amount of threads created. The best score for each experiment is in bold. Experiment 3 is shown for comparison, and the score of the milestone run on the same hardware, is 4,630,367.

| Amount of solver threads | Experiment 3  | Experiment 5a           | Experiment 5b         | Experiment 7  |
| ------------------------ | ------------- | ----------------------- | --------------------- | ------------- |
| 1                        | 79,095,705    | 87,813,296              | 87,722,522            | 88,491,355    |
| 2                        | 25,385,940    | 27,438,665              | 24,024,840            | 24,411,964    |
| 4                        | **2,437,297** | **26,427,008**          | **1,636,173**         | **2,463,415** |
| 8                        | 2,460,375     | 37,629,872              | 2,908,822             | 3,890,405     |
| 16                       | 2,919,178     | 38,783,053              | 3,595,879             | 2,520,739     |
| 24                       | 3,113,130     | 38,054,583/129,185,503* | 4,325,706/27,505,851* | 2,630,412     |
| 32                       | 3,555,118     | 37,260,787              | 14,415,404            | 3,651,868     |

\* Score on the VM. The git hash for Experiment 5a is 306a4f0a9e861ef9c67fec5870d621b4f12a1467 and for Experiment 5b it is f946f0fb8ed58af599370290b2cd1fa3cef35c04. Due to time constraints, Experiment 7 has not been run on the VM.

The results in the table mostly make sense. Experiment 5b gets faster when increasing the amount of threads until a certain point. This is reasonable, since it has to create and cancel the amount of threads for each request, so it makes sense that more threads will make it faster when utilizing more processors, until the amount gets so large where it simply just adds overhead for creating and cancelling the threads. Comparing this to Experiment 7, where the threads are not created and cancelled for each request, the score also does not get much higher when increasing the amount of threads, since there is not the same overhead, but also no increase since there are still more threads than processors. Considering how Experiment 5a and Experiment 5b are identical, except that Experiment 5b has an extra check in each iteration of the brute-force algorithm, it would have sense that Experiment 5a was a bit faster than Experiment 5b for a single thread, however, which is not the case.

The following graph shows the data from the table above. Experiment 3 is red, Experiment 5a is brown, Experiment 5b is blue and Experiment 7 is green. The milestone is black, and cannot change the amount of solver-threads it creates, so it is simply a horizontal line.

![Graph showing average score depending on amount of threads](/img/general.png)

The following graph shows the data from the table above, but only showing the interval with the lowest scores. The colors are the same as for the graph above, but Experiment 5a cannot be seen, as no part of its graph is in this interval.

![Graph showing average  score depending on amount of threads - snippet](/img/zoom.png)


As the table and the first graph shows, Experiment 5a is slower than our current solution, Experiment 3. It is even slower than the milestone. Experiment 5b and Experiment 7 could, however, have potential for being faster than Experiment 3. This is not the case, however, when finding the average score of 1000 requests instead of 100, which can be seen in the following table. The test has only been run for 4 threads, since this was the fastest for all the experiments.

|                   | Milestone  | Experiment 3 | Experiment 5a | Experiment 5b | Experiment 7 |
| ----------------- | ---------- | ------------ | ------------- | ------------- | ------------ |
| **Average score** | 11,931,975 | 7,610,410    | 245,795,619   | 9,100,102     | 8,651,707    |
| **Speedup\***     | 1          | 1.568        | 0.049         | 1.311         | 1.379        |

\* Speedup compared to milestone.

Since optimizations are done towards solving 1000 requests and not 100 requests, neither Experiment 5a, Experiment 5b or Experiment 7 will be included in the final version, since Experiment 3 has the largest speedup.

## Conclusion

Experiment 5a was slower than the milestone and Experiment 5b and Experiment 7 were faster than the milestone. When comparing Experiment 5b and Experiment 7 to the currently fastest implementation (Experiment 3), Experiment 5b was faster. This was only case, however, when solving 100 requests and not when solving 1000 requests. Since optimizations are done to improve the time it takes to solve 1000 requests, it means that neither Experiment 5a, Experiment 5b or Experiment 7 will be part of the final version.


# Eksperiment 8 - Hash Table - s204480

## Motivation
Using a linked list to store hashes and corresponding solutions a new request can be solved in $O(n)$ time if the hash has already been solved once by bruteforce. Experiment 8 test if the implementation of a hash table with $O(1)$ lookup time gives a noticeable performance improvement. 

## Setup
The hash table is an array of structs containing the hash, the solution, and a pointer to a possible next struct. A simple hash function computes the given key, the SHA256 generated hash value, into an index of the hash table array. It is a imperfect hash function and hash collisions are accommodated using linked list to store multiple keys assigned to the same index. To insert a new hash with its solution into the hash table, the two values are stored in the aforementioned struct and the key is send to the hash function to determine the index where the struct is to be placed in the array.  


## Result

| Git hash                                 | Score    | Reduction compared to Milestone |
| ---------------------------------------- | -------- | ------------------------------- |
| 4a0938569ac6ccbc6218253f8c7b84a7c622c6c6 | 40396849 | 17.98 %                         |

## Conclusion
Eksperiment 8 was faster than the milestone by almost 18 %. 

# Final 

## Motivation
From all our experiments, we want to implement the best performing server possible. 
## Setup
Experiment 3 gave us the best baseline for the final implementation, although Experiment 5b and Experiment 7 ware faster when solving 100 requests instead of 1,000.

The final solution uses an improved bruteforce found in the final folder as bruteforceFinal.c
It is improved by removing inner memcpy and instead using a void pointer. The memcmp used for checking the hash, is only run after the first three parts of the hash, have been checked individually, also reducing the runtime.
Similary a few optimizations to experiment3 where we used to copy the request each time a worker got a task. Now an array keeps track of weither the worker has the newest request, and only updates the interval if this is the case.

## Result

| Git hash                                 | Score       | % reduction compared to Experiment 3 |
| ---------------------------------------- | ----------- | ------------------------------------- |
| c0ea38dec45d2dcf09c5773e12a18af91f8539f9 | 15278678    |   8.72 %                              |

## Conclusion
We found that splitting each request in smaller bits and solving these bits until the answer is found, gave the best runtime overall, which was done in Experiment 3. For a smaller amount of requests, however, it seems like it could be faster to split the request into a set thread count, which was done in Experiment 5 and Experiment 7. Why the result differs depending on the amount of requests, is uncertain. Since the goal is 500 requests, the final version is based upon Experiment 3 using the improvements found in Experiment 8, when looking if a request has been solved already.