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
10573049,9754889,10533772,9551356,9331239,9135677,9528887

DTU results: 18390134,19332084,18465572,18296565
DTU average: 18.621.089 
# Experiment 2 - Mutexes faster than semiphores
DTU results: 19337034,18829338,18599746,18980859,19075064,18842876,18871817,19043256
DTU average: 18.947.498
local results
8483557,8037687,9231914,8934055,8011024,8585880,10016737
,8906946,8510850,9072290,9023117,8736392,8837655,9419376
# Experiment 3 - Busy waiting removed
DTU server results:
16680477,17184708,16348012


local results:
3.389.422, 3.342.682, 3.475.611,  3.489.834, 3.392.594 

average : 3.418.029
# Experiment 4
