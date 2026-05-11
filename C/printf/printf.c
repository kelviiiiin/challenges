/* printf implementation */
#include <unistd.h> // sys calls library

/*

The following are the helper functions we will create

my_strlen() // counting the number of characters
puts() // prints one string to screen - for debugging
putchar() // prints a single character
chardup() // duplicate a single character

*/

// Bitwise flags definition
#define Wait4char	1 // 00 01
#define Wait4fmt	2 // 00 10

typedef unsigned char State;

// Function-like macro for the putchar function
#define putchar(x) write(1, chardup(x), 1)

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

// int to char conversion for int case
char *itoa(int n) {
					unsigned int x, y;
					unsigned int xs[10];
					// 123 / 10 = 12 (3)
					// 12 / 10 = 1 (2)
					// (1) ...TBC

				}

// printf function signature
int printf(const char *fmt, ...) {
	// Use long for 64-bit addresses
	unsigned long *p;

	// Pointer to format string
	const char *f;
	State s;

	// Macro spills RDI, RSI, RDX, etc to memory
	Args(p);

	// Initialize state,
	s = Wait4char;
	f = fmt;

	while (*f) {
		if (s & Wait4char)
			switch(*f) {
				case '%':
					s = Wait4fmt;
					break;
				default:
					putchar(*f);
			}
		else if (s & Wait4fmt) {
			switch (*f) {
				case '%':
					putchar(*f);
					s = Wait4char;
					break;
				// Case for sending string argument
				case 's':
					puts((unsigned char *)*p);
					p++;
					s = Wait4char;
					break;
				// Case for chars
				case 'c':
					putchar((unsigned char)*p);
					p++;
					s = Wait4char;
					break;
				
				/*
				Case for int. We need to convert the int into a char without using the
				functions in the C standard library, so we write our own function
				*/
				
				
				default:
					s = Wait4char;
					p++;
					break;
			}
		}
		*f++; // increment to next character
	}

	return 0;
}

int main() {
	// Testing printing
	char *p;
	p = "Kelvin";
	char c;
	c = 'I';
	printf("%s loves food. %c am kelvin\n", p, c);

	return 0;
}