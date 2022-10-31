LIBS =  -lpthread -lssl -lcrypto
OUTPUT = server
OBJS = obj/server.o obj/bruteforce.o obj/event-handler.o obj/tcp-connection.o obj/parse-request.o obj/priority-queue.o obj/solutions.o obj/fifo-queue.o obj/threadpool.o obj/Multiple_thread_pools_experiment_4.o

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

obj/Multiple_thread_pools_experiment_4.o: src/Experiment4/Multiple_thread_pools_experiment_4.c src/Experiment4/Multiple_thread_pools_experiment_4.h
	gcc -c src/Experiment4/Multiple_thread_pools_experiment_4.c -o $@

clean:
	rm obj/* server

test:
	server & ./run-client.sh > tests/output.txt
	killall server
	./tests/test.sh
