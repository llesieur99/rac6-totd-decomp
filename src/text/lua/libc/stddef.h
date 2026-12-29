/*
** stddef.h, for the Lua files: sizes and offsets.
** Written for this repository from the standard and from the disc's code
*/

#ifndef lua_libc_stddef_h
#define lua_libc_stddef_h

typedef __SIZE_TYPE__ size_t;
typedef __PTRDIFF_TYPE__ ptrdiff_t;

#define NULL	0
#define offsetof(t,m)	((size_t)&((t *)0)->m)

#endif
