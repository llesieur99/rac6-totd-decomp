/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * lzio.c of Lua 5.0.2, the script engine of the game: the buffered reader.
 * Its 5 functions, with their names, are those of the public source; what
 * differs from it is in docs/LUA.md.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `luaZ_fill`
 * Address  : 0x0068BC68
 * Extent   : 0x0068BC68 .. 0x0068BD08 (160 bytes, 40 instructions)
 * Symbol   : `luaZ_init`
 * Address  : 0x0068BD08
 * Extent   : 0x0068BD08 .. 0x0068BD24 (28 bytes, 7 instructions)
 * Symbol   : `luaZ_openspace`
 * Address  : 0x0068BD28
 * Extent   : 0x0068BD28 .. 0x0068BDA0 (120 bytes, 30 instructions)
 * Symbol   : `luaZ_lookahead`
 * Address  : 0x0068BDA0
 * Extent   : 0x0068BDA0 .. 0x0068BE50 (176 bytes, 44 instructions)
 * Symbol   : `luaZ_read`
 * Address  : 0x0068BE50
 * Extent   : 0x0068BE50 .. 0x0068BF78 (296 bytes, 74 instructions)
 * Callee   : `luaM_realloc`, at 0x00678518 (disc)
 * Callee   : `memcpy`, at 0x0081A9A8 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Data     : `.opd`, at 0x0087E4A8 (disc), 40 bytes
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O3 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 780 bytes of the
 *            5 functions are reproduced at their addresses; the file's
 *            descriptors are the disc's, byte for byte.
 *
 * The proof
 * ---------
 * The file is compiled once, whole, and linked with each function at its
 * address, the file's data at the disc's and each string where the disc's
 * words hold it (docs/GATES.md, "A whole file and its data"):
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv lzio.c
 */

/*
** $Id: lzio.c,v 1.24 2003/03/20 16:00:56 roberto Exp $
** a generic input stream interface
** See Copyright Notice in lua.h
*/


#include "lua/libc/string.h"

#define lzio_c

#include "lua/lua.h"

#include "lua/llimits.h"
#include "lua/lmem.h"
#include "lua/lzio.h"


int luaZ_fill (ZIO *z) {
  size_t size;
  const char *buff = z->reader(NULL, z->data, &size);
  if (buff == NULL || size == 0) return EOZ;
  z->n = size - 1;
  z->p = buff;
  return char2int(*(z->p++));
}


int luaZ_lookahead (ZIO *z) {
  if (z->n == 0) {
    int c = luaZ_fill(z);
    if (c == EOZ) return c;
    z->n++;
    z->p--;
  }
  return char2int(*z->p);
}


void luaZ_init (ZIO *z, lua_Chunkreader reader, void *data, const char *name) {
  z->reader = reader;
  z->data = data;
  z->name = name;
  z->n = 0;
  z->p = NULL;
}


/* --------------------------------------------------------------- read --- */
size_t luaZ_read (ZIO *z, void *b, size_t n) {
  while (n) {
    size_t m;
    if (z->n == 0) {
      if (luaZ_fill(z) == EOZ)
        return n;  /* return number of missing bytes */
      else {
        ++z->n;  /* filbuf removed first byte; put back it */
        --z->p;
      }
    }
    m = (n <= z->n) ? n : z->n;  /* min. between n and z->n */
    memcpy(b, z->p, m);
    z->n -= m;
    z->p += m;
    b = (char *)b + m;
    n -= m;
  }
  return 0;
}

/* ------------------------------------------------------------------------ */
char *luaZ_openspace (lua_State *L, Mbuffer *buff, size_t n) {
  if (n > buff->buffsize) {
    if (n < LUA_MINBUFFER) n = LUA_MINBUFFER;
    luaM_reallocvector(L, buff->buffer, buff->buffsize, n, char);
    buff->buffsize = n;
  }
  return buff->buffer;
}


