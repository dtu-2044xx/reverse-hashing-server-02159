LIBS =  -lpthread -lssl -lcrypto -lrt
OUTPUT = server
OBJS = obj/server.o obj/bruteforce.o obj/event-handler.o obj/tcp-connection.o obj/fifo-queue.o obj/threadpool.o obj/parse-request.o obj/priority-queue.o obj/solutions.o obj/Sha_milestone.o obj/Sha_multithreaded_small_packets.o obj/Sha_multithreaded_small_packets_no_busy.o obj/Sha_multithreaded_small_packets_no_busy_experiment3.o obj/Multiple_thread_pools_experiment_4.o obj/Experiment_5_Split_request_into_threads.o obj/Experiment8_hash-table.o obj/final.o obj/bruteforceFinal.o

$(OUTPUT): $(OBJS)
	gcc $(OBJS) -o $@ $(LIBS) -O3

obj/server.o: src/server.c
	gcc -c src/server.c -o $@

obj/bruteforce.o: src/bruteforce.c src/bruteforce.h
	gcc -c src/bruteforce.c -o $@

obj/fifo-queue.o: src/fifo-queue.c src/fifo-queue.h
	gcc -c src/fifo-queue.c -o $@

obj/threadpool.o: src/threadpool.c src/threadpool.h
	gcc -c src/threadpool.c -o $@

obj/event-handler.o: src/event-handler.c src/event-handler.h
	gcc -c src/event-handler.c -o $@

obj/tcp-connection.o: src/tcp-connection.c src/tcp-connection.h
	gcc -c src/tcp-connection.c -o $@

obj/parse-request.o: src/parse-request.c src/parse-request.h
	gcc -c src/parse-request.c -o $@

obj/priority-queue.o: src/priority-queue.c src/priority-queue.h
	gcc -c src/priority-queue.c -o $@

obj/solutions.o: src/solutions.c src/solutions.h
	gcc -c src/solutions.c -o $@

obj/Sha_milestone.o: src/Milestone/Sha_milestone.c src/Milestone/Sha_milestone.h
	gcc -c src/Milestone/Sha_milestone.c -o $@


obj/Sha_multithreaded_small_packets.o: src/Experiment1/Sha_multithreaded_small_packets.c src/Experiment1/Sha_multithreaded_small_packets.h
	gcc -c src/Experiment1/Sha_multithreaded_small_packets.c -o $@

obj/Sha_multithreaded_small_packets_no_busy.o: src/Experiment2/Sha_multithreaded_small_packets_no_busy.c src/Experiment2/Sha_multithreaded_small_packets_no_busy.h
	gcc -c src/Experiment2/Sha_multithreaded_small_packets_no_busy.c -o $@

obj/Sha_multithreaded_small_packets_no_busy_experiment3.o: src/Experiment3/Sha_multithreaded_small_packets_no_busy_experiment3.c src/Experiment3/Sha_multithreaded_small_packets_no_busy_experiment3.h
	gcc -c src/Experiment3/Sha_multithreaded_small_packets_no_busy_experiment3.c -o $@

obj/Multiple_thread_pools_experiment_4.o: src/Experiment4/Multiple_thread_pools_experiment_4.c src/Experiment4/Multiple_thread_pools_experiment_4.h
	gcc -c src/Experiment4/Multiple_thread_pools_experiment_4.c -o $@

obj/Experiment_5_Split_request_into_threads.o: src/Experiment5/Split_request_into_threads.c src/Experiment5/Split_request_into_threads.h
	gcc -c src/Experiment5/Split_request_into_threads.c -o $@

obj/Experiment8_hash-table.o: src/Experiment8/hash-table.c src/Experiment8/hash-table.h
	gcc -c src/Experiment8/hash-table.c -o $@

obj/final.o: src/Final/final.c src/Final/final.h
	gcc -c src/Final/final.c -o $@

obj/bruteforceFinal.o: src/Final/bruteforceFinal.c src/Final/bruteforceFinal.h
	gcc -c src/Final/bruteforceFinal.c -o $@



clean:
	rm obj/* server

test:
	server & ./run-client.sh > tests/output.txt
	killall server
	./tests/test.sh
