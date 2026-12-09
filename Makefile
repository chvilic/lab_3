
.PHONY: all clean
all: programm
clean:
	rm -rf main *.o *.exe *.txt
main.o: main.c utils.h
	gcc -c -o main.o main.c
stack_input.o: stack_input.c utils.h
	gcc -c -o stack_input.o stack_input.c
merging.o: merging.c utils.h
	gcc -c -o merging.o merging.c
direct_connection.o: direct_connection.c utils.h
	gcc -c -o direct_connection.o direct_connection.c
work_with_file.o: work_with_file.c utils.h
	gcc -c -o work_with_file.o work_with_file.c
programm: main.o stack_input.o merging.o direct_connection.o work_with_file.o
	gcc -o programm main.o stack_input.o merging.o direct_connection.o work_with_file.o


