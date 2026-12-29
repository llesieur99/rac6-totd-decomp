/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * lobject.c of Lua 5.0.2, the script engine of the game: the functions on
 * values.  Its 7 functions, with their names, are those of the public
 * source; what differs from it is in docs/LUA.md.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `luaO_int2fb`
 * Address  : 0x006787D0
 * Extent   : 0x006787D0 .. 0x00678808 (56 bytes, 14 instructions)
 * Symbol   : `luaO_log2`
 * Address  : 0x00678808
 * Extent   : 0x00678808 .. 0x006788B0 (168 bytes, 42 instructions)
 * Symbol   : `luaO_rawequalObj`
 * Address  : 0x006788B0
 * Extent   : 0x006788B0 .. 0x00678938 (136 bytes, 34 instructions)
 * Symbol   : `luaO_chunkid`
 * Address  : 0x00678938
 * Extent   : 0x00678938 .. 0x00678BD8 (672 bytes, 168 instructions)
 * Symbol   : `luaO_str2d`
 * Address  : 0x00678BD8
 * Extent   : 0x00678BD8 .. 0x00678CB0 (216 bytes, 54 instructions)
 * Symbol   : `luaO_pushvfstring`
 * Address  : 0x00678CB0
 * Extent   : 0x00678CB0 .. 0x006790B0 (1024 bytes, 256 instructions)
 * Symbol   : `luaO_pushfstring`
 * Address  : 0x006790B0
 * Extent   : 0x006790B0 .. 0x006790F8 (72 bytes, 18 instructions)
 * Callee   : `luaD_growstack`, at 0x00672130 (disc)
 * Callee   : `luaS_newlstr`, at 0x0067EFA8 (disc)
 * Callee   : `luaV_concat`, at 0x00689158 (disc)
 * Callee   : `strcat`, at 0x0081E070 (disc)
 * Callee   : `strchr`, at 0x0081E190 (disc)
 * Callee   : `strcspn`, at 0x0081E8D8 (disc)
 * Callee   : `strlen`, at 0x0081E9B8 (disc)
 * Callee   : `strncat`, at 0x0081EA68 (disc)
 * Callee   : `strncpy`, at 0x0081EDE8 (disc)
 * Callee   : `sub_823B98`, at 0x00823B98 (disc)
 * Global   : `g_10143D60`, at 0x10143D60 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008AA0BC (disc), the first of the file's 8 TOC entries
 * Data     : `.opd`, at 0x0087E1E0 (disc), 56 bytes
 * Data     : `.rodata`, at 0x1002B578 (disc), 264 bytes
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O3 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 2,344 bytes of
 *            the 7 functions are reproduced at their addresses; the file's
 *            descriptors, TOC entries, tables and constants and strings are
 *            the disc's, byte for byte.
 *
 * The proof
 * ---------
 * The file is compiled once, whole, and linked with each function at its
 * address, the file's data at the disc's and each string where the disc's
 * words hold it (docs/GATES.md, "A whole file and its data"):
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv lobject.c
 */

/*
** $Id: lobject.c,v 1.97 2003/04/03 13:35:34 roberto Exp $
** Some generic functions over Lua objects
** See Copyright Notice in lua.h
*/

#include "lua/libc/ctype.h"
#include "lua/libc/stdarg.h"
#include "lua/libc/stdlib.h"
#include "lua/libc/string.h"

#define lobject_c

#include "lua/lua.h"

#include "lua/ldo.h"
#include "lua/lmem.h"
#include "lua/lobject.h"
#include "lua/lstate.h"
#include "lua/lstring.h"
#include "lua/lvm.h"


/* function to convert a string to a lua_Number */
#ifndef lua_str2number
#define lua_str2number(s,p)     strtod((s), (p))
#endif


const TObject luaO_nilobject = {LUA_TNIL, {NULL}};


/*
** converts an integer to a "floating point byte", represented as
** (mmmmmxxx), where the real value is (xxx) * 2^(mmmmm)
*/
int luaO_int2fb (unsigned int x) {
  int m = 0;  /* mantissa */
  while (x >= (1<<3)) {
    x = (x+1) >> 1;
    m++;
  }
  return (m << 3) | cast(int, x);
}


int luaO_log2 (unsigned int x) {
  static const lu_byte log_8[255] = {
    0,
    1,1,
    2,2,2,2,
    3,3,3,3,3,3,3,3,
    4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,
    5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,
    6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,
    6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7
  };
  if (x >= 0x00010000) {
    if (x >= 0x01000000) return log_8[((x>>24) & 0xff) - 1]+24;
    else return log_8[((x>>16) & 0xff) - 1]+16;
  }
  else {
    if (x >= 0x00000100) return log_8[((x>>8) & 0xff) - 1]+8;
    else if (x) return log_8[(x & 0xff) - 1];
    return -1;  /* special `log' for 0 */
  }
}


int luaO_rawequalObj (const TObject *t1, const TObject *t2) {
  if (ttype(t1) != ttype(t2)) return 0;
  else switch (ttype(t1)) {
    case LUA_TNIL:
      return 1;
    case LUA_TNUMBER:
      return nvalue(t1) == nvalue(t2);
    case LUA_TBOOLEAN:
      return bvalue(t1) == bvalue(t2);  /* boolean true must be 1 !! */
    case LUA_TLIGHTUSERDATA:
      return pvalue(t1) == pvalue(t2);
    default:
      lua_assert(iscollectable(t1));
      return gcvalue(t1) == gcvalue(t2);
  }
}


int luaO_str2d (const char *s, lua_Number *result) {
  char *endptr;
  lua_Number res = lua_str2number(s, &endptr);
  if (endptr == s) return 0;  /* no conversion */
  while (isspace((unsigned char)(*endptr))) endptr++;
  if (*endptr != '\0') return 0;  /* invalid trailing characters? */
  *result = res;
  return 1;
}



static void pushstr (lua_State *L, const char *str) {
  setsvalue2s(L->top, luaS_new(L, str));
  incr_top(L);
}


/* this function handles only `%d', `%c', %f, and `%s' formats */
const char *luaO_pushvfstring (lua_State *L, const char *fmt, va_list argp) {
  int n = 1;
  pushstr(L, "");
  for (;;) {
    const char *e = strchr(fmt, '%');
    if (e == NULL) break;
    setsvalue2s(L->top, luaS_newlstr(L, fmt, e-fmt));
    incr_top(L);
    switch (*(e+1)) {
      case 's':
        pushstr(L, va_arg(argp, char *));
        break;
      case 'c': {
        char buff[2];
        buff[0] = cast(char, va_arg(argp, int));
        buff[1] = '\0';
        pushstr(L, buff);
        break;
      }
      case 'd':
        setnvalue(L->top, cast(lua_Number, va_arg(argp, int)));
        incr_top(L);
        break;
      case 'f':
        setnvalue(L->top, cast(lua_Number, va_arg(argp, l_uacNumber)));
        incr_top(L);
        break;
      case '%':
        pushstr(L, "%");
        break;
      default: lua_assert(0);
    }
    n += 2;
    fmt = e+2;
  }
  pushstr(L, fmt);
  luaV_concat(L, n+1, L->top - L->base - 1);
  L->top -= n;
  return svalue(L->top - 1);
}


const char *luaO_pushfstring (lua_State *L, const char *fmt, ...) {
  const char *msg;
  va_list argp;
  va_start(argp, fmt);
  msg = luaO_pushvfstring(L, fmt, argp);
  va_end(argp);
  return msg;
}


void luaO_chunkid (char *out, const char *source, int bufflen) {
  if (*source == '=') {
    strncpy(out, source+1, bufflen);  /* remove first char */
    out[bufflen-1] = '\0';  /* ensures null termination */
  }
  else {  /* out = "source", or "...source" */
    if (*source == '@') {
      int l;
      source++;  /* skip the `@' */
      bufflen -= sizeof(" `...' ");
      l = strlen(source);
      strcpy(out, "");
      if (l>bufflen) {
        source += (l-bufflen);  /* get last part of file name */
        strcat(out, "...");
      }
      strcat(out, source);
    }
    else {  /* out = [string "string"] */
      int len = strcspn(source, "\n");  /* stop at first newline */
      bufflen -= sizeof(" [string \"...\"] ");
      if (len > bufflen) len = bufflen;
      strcpy(out, "[string \"");
      if (source[len] != '\0') {  /* must truncate? */
        strncat(out, source, len);
        strcat(out, "...");
      }
      else
        strcat(out, source);
      strcat(out, "\"]");
    }
  }
}
