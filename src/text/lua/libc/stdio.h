/*
** stdio.h, for the Lua files: files.
** Written for this repository from the standard and from the disc's code
*/

#ifndef lua_libc_stdio_h
#define lua_libc_stdio_h

#include "stddef.h"
#include "stdarg.h"

typedef struct { char opaque[104]; } FILE;

extern FILE g_10143DC8, g_10143E30, g_10143E98;

#define stdin	(&g_10143DC8)
#define stdout	(&g_10143E30)
#define stderr	(&g_10143E98)

#define EOF	(-1)
#define BUFSIZ	512
#define SEEK_SET	0
#define SEEK_CUR	1
#define SEEK_END	2

FILE *fopen (const char *name, const char *mode);
int fclose (FILE *f);
int fflush (FILE *f);
char *fgets (char *s, int n, FILE *f);
int fprintf (FILE *f, const char *format, ...);
int fputs (const char *s, FILE *f);
size_t fread (void *p, size_t size, size_t n, FILE *f);
size_t fwrite (const void *p, size_t size, size_t n, FILE *f);
int fscanf (FILE *f, const char *format, ...);
int fseek (FILE *f, long offset, int whence);
long ftell (FILE *f);
int feof (FILE *f);
int ferror (FILE *f);
int getc (FILE *f);
int sprintf (char *s, const char *format, ...);
FILE *tmpfile (void);
int ungetc (int c, FILE *f);

/* given back to the compiler, under the gate's -fno-builtin */
#define fprintf	__builtin_fprintf
#define fputs	__builtin_fputs
#define sprintf	__builtin_sprintf

#endif
