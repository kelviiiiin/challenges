/* printf implementation */
#include <unistd.h> // sys calls library

/*

The following are the helper functions we will create

my_strlen() // counting the number of characters
puts() // prints one string to screen - for debugging
putschar() // prints a single character
chardup() // duplicate a single character

*/

// Function-like macro for the putschar function
#define putschar(x) write(1, chardup(x), 1)

// Include custom header file for spilling variable arguments from registers to the stack
#include "x86args.h"

char *chardup(const char c) {
	static char buf[2];
	char *p;
	p = buf;
	*p++ = c;
	*p-- = 0;

	return buf;
}

unsigned int my_strlen(const char *str) {
	unsigned int n;
	const char *p;

	for(p = str, n = 0; *p; p++, n++);
	
	return n;
}

int puts(const char *str) {
	unsigned int n;

	n = my_strlen(str);
	if (n < 1) {
		return -1;
	}

	return write(1, str, n);
}

// printf function signature
int printf(const char *fmt, ...) {
	// Use long for 64-bit addresses
	unsigned long *p;

	// Macro spills RDI, RSI, RDX, etc to memory
	Args(p);

	// Dereterence *p to get the address, then cast to char*
	puts((unsigned char *)*p);

	p++;

	puts((unsigned char *)*p);

	return 0;
}

int main() {
	// Testing the functions
	printf("%s\n", "ARG 2", "ARG 3");
	return 0;
}
