/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * lmem.c of Lua 5.0.2, the script engine of the game: the interface to the
 * allocator.  Its 2 functions, with their names, are those of the public
 * source; what differs from it is in docs/LUA.md.  The allocator is the
 * studio's: it is given the file, the line and the function of the call.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `luaM_realloc`
 * Address  : 0x00678518
 * Extent   : 0x00678518 .. 0x00678628 (272 bytes, 68 instructions)
 * Symbol   : `luaM_growaux`
 * Address  : 0x00678628
 * Extent   : 0x00678628 .. 0x006787D0 (424 bytes, 106 instructions)
 * Callee   : `luaD_throw`, at 0x00671D38 (disc)
 * Callee   : `luaG_runerror`, at 0x006711B0 (disc)
 * Callee   : `sub_6673E0`, at 0x006673E0 (disc)
 * Callee   : `sub_667428`, at 0x00667428 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008AA0B0 (disc), the first of the file's 3 TOC entries
 * Data     : `.opd`, at 0x0087E1D0 (disc), 16 bytes
 * Data     : `.rodata`, at 0x1002B510 (disc), 16 bytes
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O3 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 696 bytes of the
 *            2 functions are reproduced at their addresses; the file's
 *            descriptors, TOC entries, tables and constants and strings are
 *            the disc's, byte for byte.
 *
 * The proof
 * ---------
 * The file is compiled once, whole, and linked with each function at its
 * address, the file's data at the disc's and each string where the disc's
 * words hold it (docs/GATES.md, "A whole file and its data"):
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv lmem.c
 */

/*
** $Id: lmem.c,v 1.61 2002/12/04 17:38:31 roberto Exp $
** Interface to Memory Manager
** See Copyright Notice in lua.h
*/


#include "lua/libc/stdlib.h"

#define lmem_c

#include "lua/lua.h"

#include "lua/ldebug.h"
#include "lua/ldo.h"
#include "lua/lmem.h"
#include "lua/lobject.h"
#include "lua/lstate.h"



/*
** definition for realloc function. It must assure that l_realloc(NULL,
** 0, x) allocates a new block (ANSI C assures that). (`os' is the old
** block size; some allocators may use that.)
*/
/*
** the studio's allocator takes the place of the call: the file, the line
** and the function (this file's lines 88 and 80, on the disc)
*/
#define LMEM_FILE	"x:/rcf/code/disc/pending/sdk/lua/src/lmem.c"

void *sub_667428 (void *block, size_t size, const char *file, int line,
                  const char *function);
void sub_6673E0 (void *block, const char *file, int line,
                 const char *function);

#ifndef l_realloc
#define l_realloc(b,os,s)	sub_667428(b, s, LMEM_FILE, 88, __FUNCTION__)
#endif

/*
** definition for free function. (`os' is the old block size; some
** allocators may use that.)
*/
#ifndef l_free
#define l_free(b,os)	sub_6673E0(b, LMEM_FILE, 80, __FUNCTION__)
#endif


#define MINSIZEARRAY	4


void *luaM_growaux (lua_State *L, void *block, int *size, int size_elems,
                    int limit, const char *errormsg) {
  void *newblock;
  int newsize = (*size)*2;
  if (newsize < MINSIZEARRAY)
    newsize = MINSIZEARRAY;  /* minimum size */
  else if (*size >= limit/2) {  /* cannot double it? */
    if (*size < limit - MINSIZEARRAY)  /* try something smaller... */
      newsize = limit;  /* still have at least MINSIZEARRAY free places */
    else luaG_runerror(L, errormsg);
  }
  newblock = luaM_realloc(L, block,
                          cast(lu_mem, *size)*cast(lu_mem, size_elems),
                          cast(lu_mem, newsize)*cast(lu_mem, size_elems));
  *size = newsize;  /* update only when everything else is OK */
  return newblock;
}


/*
** generic allocation routine.
*/
void *luaM_realloc (lua_State *L, void *block, lu_mem oldsize, lu_mem size) {
  lua_assert((oldsize == 0) == (block == NULL));
  if (size == 0) {
    if (block != NULL) {
      l_free(block, oldsize);
      block = NULL;
    }
    else return NULL;  /* avoid `nblocks' computations when oldsize==size==0 */
  }
  else if (size >= MAX_SIZET)
    luaG_runerror(L, "memory allocation error: block too big");
  else {
    block = l_realloc(block, oldsize, size);
    if (block == NULL) {
      if (L)
        luaD_throw(L, LUA_ERRMEM);
      else return NULL;  /* error before creating state! */
    }
  }
  if (L) {
    lua_assert(G(L) != NULL && G(L)->nblocks > 0);
    G(L)->nblocks -= oldsize;
    G(L)->nblocks += size;
  }
  return block;
}

