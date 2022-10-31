# Experiments
Before the experiments began, we benchmarked our milestone on the OS-challenge server.
in our benchmark, we have implemented the following
 - LinkedList queue
 - Linked list lookup table
 - A simple multithreading, where each SHA is proccessed on it's own thread.
Our results on the DTU server was 
46912712,49209078,50843354,51029900,49505678,49152505,50004891,49429497,47067762,49350624

average : 49.250.600

# Experiment 1 - Splitting each task into small bits, solving one SHA at a time 
10573049

# Experiment 2 - Mutexes faster than semiphores
local results
11.139.728, 11.403.794, 10.886.337, 10.692.985, 11.232.127


# Experiment 3 - Busy waiting removed

local results:
3.389.422, 3.342.682, 3.475.611,  3.489.834, 3.392.594 

average : 3.418.029
# Experiment 4
