/*
** limits.h, for the Lua files: the limits the files use.
** Written for this repository from the standard and from the disc's code
*/

#ifndef lua_libc_limits_h
#define lua_libc_limits_h

#define UCHAR_MAX	255
#define INT_MAX	2147483647
#define LONG_MAX	__LONG_MAX__
#define ULONG_MAX	(LONG_MAX*2UL+1UL)

#endif
