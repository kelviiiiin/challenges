/*
 *
 * Args64 macro for x86_64
 * Manually pushes the register-based arguments onto the stack
 * so we can access them as a continuous array of memory.
 *
 * AI Generated. I don't know inline assembly :(
 *
 */

#ifndef x86ARGS
#define x86ARGS

#define Args(arg) \
	unsigned long _reg_args[6]; \
	__asm__ volatile ( \
		"mov %%rdi, %0\n\t"  \
		"mov %%rsi, %1\n\t" \
		"mov %%rdx, %2\n\t" \
		"mov %%rcx, %3\n\t" \
		"mov %%r8, %4\n\t" \
		"mov %%r9, %5" \
		: "=m"(_reg_args[0]), "=m"(_reg_args[1]), "=m"(_reg_args[2]), \
          	"=m"(_reg_args[3]), "=m"(_reg_args[4]), "=m"(_reg_args[5]) \
    	); \
    	arg = (unsigned long *)&_reg_args[1]; // Start at index 1 because index 0 is the format string

#endif
