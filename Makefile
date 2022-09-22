output: server.o bruteforce.o
	gcc server.c priority-queue.c event-handler.c tcp-connection.c bruteforce.c -o server.out -pthread -lssl -lcrypto
	gcc client.c -o client.out -lssl -lcrypto

main.o: server.c
	gcc -c server.c

bruteforce.o: bruteforce.c bruteforce.h
	gcc -c bruteforce.c

event-handler.o: event-handler.c event-handler.h
	gcc -c event-handler.c

tcp-connection.o: tcp-connection.c tcp-connection.h
	gcc -c tcp-connection.c

priority-queue.o: priority-queue.c priority-queue.h
	gcc -c priority-queue.c

clean:
	rm *.o *.out