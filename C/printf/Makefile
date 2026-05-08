ALL=printf

all: ${ALL}
clean:
	rm -rf ${ALL} *.o

# printf
printf.o: printf.c
	# I flag finds custom header files in project dir
	gcc -Iincludes -c printf.c
printf: printf.o
	gcc -O0 -Iincludes printf.c -o printf
