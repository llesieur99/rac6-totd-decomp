/*
** time.h, for the Lua files: dates: a time is 64 bits wide.
** Written for this repository from the standard and from the disc's code
*/

#ifndef lua_libc_time_h
#define lua_libc_time_h

#include "stddef.h"

typedef long long time_t;

struct tm {
  int tm_sec, tm_min, tm_hour, tm_mday, tm_mon, tm_year, tm_wday, tm_yday,
      tm_isdst;
};

double difftime (time_t a, time_t b);
struct tm *gmtime (const time_t *t);
struct tm *localtime (const time_t *t);
time_t mktime (struct tm *t);
size_t strftime (char *s, size_t n, const char *format, const struct tm *t);
time_t time (time_t *t);

#endif
