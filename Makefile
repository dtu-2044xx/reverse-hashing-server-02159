output: server.o bruteforce.o event-handler.o tcp-connection.o
	gcc server.c event-handler.c tcp-connection.c bruteforce.c -o server.out -lpthread -lssl -lcrypto

server.o: server.c
	gcc -c server.c

bruteforce.o: bruteforce.c bruteforce.h
	gcc -c bruteforce.c

event-handler.o: event-handler.c event-handler.h
	gcc -c event-handler.c

tcp-connection.o: tcp-connection.c tcp-connection.h
	gcc -c tcp-connection.c

clean:
	rm *.o *.out