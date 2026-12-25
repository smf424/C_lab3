main: main.o series.o queue.o sort.o
	gcc main.o series.o queue.o sort.o -o main

main.o: main.c series.h queue.h
	gcc -std=c17 -c main.c -o main.o

series.o: series.c series.h queue.h sort.h
	gcc -std=c17 -c series.c -o series.o

queue.o: queue.c queue.h
	gcc -std=c17 -c queue.c -o queue.o

sort.o: sort.c sort.h series.h queue.h
	gcc -std=c17 -c sort.c -o sort.o
