/*
** setjmp.h, for the Lua files: the saved context is 544 bytes.
** Written for this repository from the standard and from the disc's code
*/

#ifndef lua_libc_setjmp_h
#define lua_libc_setjmp_h

typedef unsigned int jmp_buf[136];

int setjmp (jmp_buf env) __attribute__((returns_twice));
void longjmp (jmp_buf env, int value) __attribute__((noreturn));

#endif
