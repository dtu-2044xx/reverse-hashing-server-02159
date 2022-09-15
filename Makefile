output: server.o bruteforce.o
	gcc server.c event-handler.c tcp-connection.c -o server.out -pthread
	gcc client.c -o client.out

main.o: server.c
	gcc -c server.c

bruteforce.o: bruteforce.c bruteforce.h
	gcc -c bruteforce.c

event-handler.o: event-handler.c event-handler.h
	gcc -c event-handler.c

tcp-connection.o: tcp-connection.c tcp-connection.h
	gcc -c tcp-connection.c

clean:
	rm *.o *.out server