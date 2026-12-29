/*
** stdlib.h, for the Lua files: conversions, exits and random numbers.
** Written for this repository from the standard and from the disc's code
*/

#ifndef lua_libc_stdlib_h
#define lua_libc_stdlib_h

#include "stddef.h"

#define EXIT_FAILURE	1
#define EXIT_SUCCESS	0
#define RAND_MAX	0x3FFFFFFF

int abs (int x);
void exit (int status) __attribute__((noreturn));
int rand (void);
void srand (unsigned int seed);
unsigned long strtoul (const char *s, char **end, int base);

/* the library's number reader, with the exponent it adds */
double sub_823B98 (const char *s, char **end, long exponent);

#define strtod(s,end)	sub_823B98(s, end, 0)

/* given back to the compiler, under the gate's -fno-builtin */
#define abs	__builtin_abs

#endif
