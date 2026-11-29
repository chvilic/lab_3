.PHONY: all clean install uninstall
all: programm
clean:
	rm -rf main *.o
main.o: main.c
	gcc -c -o main.o main.c
stack_input.o: stack_input.c
	gcc -c -o stack_input.o stack_input.c
merging.o: merging.c
	gcc -c -o merging.o merging.c
direct_connection.o: direct_connection.c
	gcc -c -o direct_connection.o direct_connection.c
work_with_file.o: work_with_file.c
	gcc -c -o work_with_file.o work_with_file.c
programm: main.o stack_input.o merging.o direct_connection.o work_with_file.o
	gcc -o programm main.o stack_input.o merging.o direct_connection.o work_with_file.o
install:
	install ./programm /usr/local/bin
uninstall:
	rm -rf /usr/local/bin/programm

