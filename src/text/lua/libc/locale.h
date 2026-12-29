/*
** locale.h, for the Lua files: locales.
** Written for this repository from the standard and from the disc's code
*/

#ifndef lua_libc_locale_h
#define lua_libc_locale_h

#define LC_ALL	0x3F
#define LC_COLLATE	1
#define LC_CTYPE	2
#define LC_MONETARY	4
#define LC_NUMERIC	8
#define LC_TIME	16

char *setlocale (int category, const char *locale);

#endif
