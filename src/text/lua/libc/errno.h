/*
** errno.h, for the Lua files: the error number is reached through a call.
** Written for this repository from the standard and from the disc's code
*/

#ifndef lua_libc_errno_h
#define lua_libc_errno_h

int *sub_8144E0 (void);

#define errno	(*sub_8144E0())

#endif
