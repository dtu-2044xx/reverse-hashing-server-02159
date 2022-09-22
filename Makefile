output: server.o bruteforce.o event-handler.o tcp-connection.o parse-request.o
	gcc server.c event-handler.c tcp-connection.c priority-queue.c bruteforce.c parse-request.c -o server.out -lpthread -lssl -lcrypto

server.o: server.c
	gcc -c server.c

bruteforce.o: bruteforce.c bruteforce.h
	gcc -c bruteforce.c

event-handler.o: event-handler.c event-handler.h
	gcc -c event-handler.c

tcp-connection.o: tcp-connection.c tcp-connection.h
	gcc -c tcp-connection.c

priority-queue.o: priority-queue.c priority-queue.h
	gcc -c priority-queue.c
	
parse-request.o: parse-request.c parse-request.h
	gcc -c parse-request.c

clean:
	rm *.o *.out

test:
	server.out & ./run-client.sh > tests/output.txt
	killall server.out
	./tests/test.sh