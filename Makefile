output: server.o bruteforce.o
	gcc server.o bruteforce.o -o server -lssl -lcrypto

main.o: server.c
	gcc -c server.c

bruteforce.o: bruteforce.c bruteforce.h
	gcc -c bruteforce.c

clean:
	rm *.o server