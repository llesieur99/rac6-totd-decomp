/*
** string.h, for the Lua files: strings and memory.
** Written for this repository from the standard and from the disc's code
*/

#ifndef lua_libc_string_h
#define lua_libc_string_h

#include "stddef.h"

void *memchr (const void *s, int c, size_t n);
int memcmp (const void *a, const void *b, size_t n);
void *memcpy (void *d, const void *s, size_t n);
void *memset (void *d, int c, size_t n);
char *strcat (char *d, const char *s);
char *strchr (const char *s, int c);
int strcmp (const char *a, const char *b);
int strcoll (const char *a, const char *b);
char *strcpy (char *d, const char *s);
size_t strcspn (const char *s, const char *set);
char *strerror (int e);
size_t strlen (const char *s);
char *strncat (char *d, const char *s, size_t n);
int strncmp (const char *a, const char *b, size_t n);
char *strncpy (char *d, const char *s, size_t n);
char *strpbrk (const char *s, const char *set);
char *strrchr (const char *s, int c);
size_t strspn (const char *s, const char *set);
char *strstr (const char *s, const char *t);

/*
** The gate compiles with -fno-builtin; the studio did not, and the names
** the compiler knows are given back to it
*/

#define memcmp	__builtin_memcmp
#define memcpy	__builtin_memcpy
#define strcat	__builtin_strcat
#define strchr	__builtin_strchr
#define strcmp	__builtin_strcmp
#define strcpy	__builtin_strcpy
#define strcspn	__builtin_strcspn
#define strlen	__builtin_strlen
#define strncat	__builtin_strncat
#define strncpy	__builtin_strncpy
#define strpbrk	__builtin_strpbrk

#endif
