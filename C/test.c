#include <unistd.h>

unsigned int my_strlen(const char *str) {
	unsigned int n;
	const char *p;

	for (p = str, n = 0; *p; p++, n++);

	return n;
}

// unsigned int length;
// length = my_strlen("food\n");
// printf("The length of the string is %d.", length);
	
char *chardup(const char *c) {
	static char buf[2];
	char *p;
	p = buf;
	*p++ = *c;
	*p-- = 0;
	return buf;
}
	
// char *out;
// out = chardup("h");
// printf("%c", out);

int puts(const char *str) {
	unsigned int n;

	n = my_strlen(str);
	if (n < 1) {
		return -1;
	}

	return write(1, str, n);
}


int main() {
	puts("Hello world!");

	return 0;
}
