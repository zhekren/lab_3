.PHONY: all run clean

all: lab_3.out

lab_3.out: main.o stack.o sorting.o file_work.o
    cc main.o stack.o sorting.o file_work.o -o lab_3.out

main.o: main.c common.h
    cc -c main.c -o main.o

stack.o: stack.c common.h
    cc -c stack.c -o stack.o

sorting.o: sorting.c common.h
    cc -c sorting.c -o sorting.o

file_work.o: file_work.c common.h
    cc -c file_work.c -o file_work.o

run: lab_3.out
    ./lab_3.out

clean:
    rm -f main.o stack.o sorting.o file_work.o lab_3.out