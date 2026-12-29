/*
** stdarg.h, for the Lua files: variable arguments.
** Written for this repository from the standard and from the disc's code
*/

#ifndef lua_libc_stdarg_h
#define lua_libc_stdarg_h

typedef __builtin_va_list va_list;

#define va_start(a,b)	__builtin_va_start(a,b)
#define va_arg(a,t)	__builtin_va_arg(a,t)
#define va_end(a)	__builtin_va_end(a)

#endif
