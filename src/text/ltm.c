/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * ltm.c of Lua 5.0.2, the script engine of the game: the tag methods.  Its
 * 3 functions, with their names, are those of the public source; what
 * differs from it is in docs/LUA.md.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `luaT_gettmbyobj`
 * Address  : 0x006857D8
 * Extent   : 0x006857D8 .. 0x00685858 (128 bytes, 32 instructions)
 * Symbol   : `luaT_gettm`
 * Address  : 0x00685858
 * Extent   : 0x00685858 .. 0x006858DC (132 bytes, 33 instructions)
 * Symbol   : `luaT_init`
 * Address  : 0x006858E0
 * Extent   : 0x006858E0 .. 0x006859B0 (208 bytes, 52 instructions)
 * Callee   : `luaH_getstr`, at 0x00683070 (disc)
 * Callee   : `luaS_newlstr`, at 0x0067EFA8 (disc)
 * Callee   : `rodata.str1.8`, at 0x1002AE88 (disc)
 * Callee   : `strlen`, at 0x0081E9B8 (disc)
 * Global   : `luaO_nilobject`, at 0x1002B678 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008AA22C (disc), the first of the file's 2 TOC entries
 * Data     : `.data.rel.ro.local`, at 0x00840FC0 (disc), 96 bytes
 * Data     : `.opd`, at 0x0087E428 (disc), 24 bytes
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O3 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 468 bytes of the
 *            3 functions are reproduced at their addresses; the file's
 *            descriptors, TOC entries, tables and constants and strings are
 *            the disc's, byte for byte.
 *
 * The proof
 * ---------
 * The file is compiled once, whole, and linked with each function at its
 * address, the file's data at the disc's and each string where the disc's
 * words hold it (docs/GATES.md, "A whole file and its data"):
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv ltm.c
 */

/*
** $Id: ltm.c,v 1.106 2003/04/03 13:35:34 roberto Exp $
** Tag methods
** See Copyright Notice in lua.h
*/


#include "lua/libc/string.h"

#define ltm_c

#include "lua/lua.h"

#include "lua/lobject.h"
#include "lua/lstate.h"
#include "lua/lstring.h"
#include "lua/ltable.h"
#include "lua/ltm.h"



const char *const luaT_typenames[] = {
  "nil", "boolean", "userdata", "number",
  "string", "table", "function", "userdata", "thread"
};


void luaT_init (lua_State *L) {
  static const char *const luaT_eventname[] = {  /* ORDER TM */
    "__index", "__newindex",
    "__gc", "__mode", "__eq",
    "__add", "__sub", "__mul", "__div",
    "__pow", "__unm", "__lt", "__le",
    "__concat", "__call"
  };
  int i;
  for (i=0; i<TM_N; i++) {
    G(L)->tmname[i] = luaS_new(L, luaT_eventname[i]);
    luaS_fix(G(L)->tmname[i]);  /* never collect these names */
  }
}


/*
** function to be used with macro "fasttm": optimized for absence of
** tag methods
*/
const TObject *luaT_gettm (Table *events, TMS event, TString *ename) {
  const TObject *tm = luaH_getstr(events, ename);
  lua_assert(event <= TM_EQ);
  if (ttisnil(tm)) {  /* no tag method? */
    events->flags |= cast(lu_byte, 1u<<event);  /* cache this fact */
    return NULL;
  }
  else return tm;
}


const TObject *luaT_gettmbyobj (lua_State *L, const TObject *o, TMS event) {
  TString *ename = G(L)->tmname[event];
  switch (ttype(o)) {
    case LUA_TTABLE:
      return luaH_getstr(hvalue(o)->metatable, ename);
    case LUA_TUSERDATA:
      return luaH_getstr(uvalue(o)->uv.metatable, ename);
    default:
      return &luaO_nilobject;
  }
}

