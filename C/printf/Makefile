ALL=printf

all: ${ALL}
clean:
	rm -rf ${ALL} *.o

# printf
printf.o: printf.c
	gcc -c printf.c
printf: printf.o
	gcc -O0 printf.c -o printf
