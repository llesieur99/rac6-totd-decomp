/*
** ctype.h, for the Lua files: a table of flags, indexed by the character.
** Written for this repository from the standard and from the disc's code
*/

#ifndef lua_libc_ctype_h
#define lua_libc_ctype_h

extern const short *g_10143D60;

#define char_flags(c,flags)	(g_10143D60[(int)(c)] & (flags))

#define isalnum(c)	char_flags(c, 0x232)
#define isalpha(c)	char_flags(c, 0x212)
#define iscntrl(c)	char_flags(c, 0x080)
#define isdigit(c)	char_flags(c, 0x020)
#define islower(c)	char_flags(c, 0x010)
#define isprint(c)	char_flags(c, 0x23E)
#define ispunct(c)	char_flags(c, 0x008)
#define isspace(c)	char_flags(c, 0x144)
#define isupper(c)	char_flags(c, 0x002)
#define isxdigit(c)	char_flags(c, 0x001)

static inline int tolower (int c) { return isupper(c) ? c + 32 : c; }
static inline int toupper (int c) { return islower(c) ? c - 32 : c; }

#endif
