/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * lapi.c of Lua 5.0.2, the script engine of the game: the API the host
 * calls.  Its 66 functions, with their names, are those of the public
 * source; what differs from it is in docs/LUA.md.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `lua_xmove`
 * Address  : 0x006685F0
 * Extent   : 0x006685F0 .. 0x00668668 (120 bytes, 30 instructions)
 * Symbol   : `lua_atpanic`
 * Address  : 0x00668668
 * Extent   : 0x00668668 .. 0x0066867C (20 bytes, 5 instructions)
 * Symbol   : `lua_gettop`
 * Address  : 0x00668680
 * Extent   : 0x00668680 .. 0x00668698 (24 bytes, 6 instructions)
 * Package  : NPUA80965 v01.00, at 0x00691190 .. 0x006911A8
 * Symbol   : `lua_typename`
 * Address  : 0x00668700
 * Extent   : 0x00668700 .. 0x00668730 (48 bytes, 12 instructions)
 * Symbol   : `lua_pushnil`
 * Address  : 0x00668730
 * Extent   : 0x00668730 .. 0x0066874C (28 bytes, 7 instructions)
 * Symbol   : `lua_pushnumber`
 * Address  : 0x00668750
 * Extent   : 0x00668750 .. 0x00668770 (32 bytes, 8 instructions)
 * Package  : NPUA80965 v01.00, at 0x00691254 .. 0x00691274
 * Symbol   : `lua_pushboolean`
 * Address  : 0x00668770
 * Extent   : 0x00668770 .. 0x006687A0 (48 bytes, 12 instructions)
 * Symbol   : `lua_pushlightuserdata`
 * Address  : 0x006687A0
 * Extent   : 0x006687A0 .. 0x006687C0 (32 bytes, 8 instructions)
 * Package  : NPUA80965 v01.00, at 0x00691528 .. 0x00691548
 * Symbol   : `lua_getgcthreshold`
 * Address  : 0x006687C0
 * Extent   : 0x006687C0 .. 0x006687D0 (16 bytes, 4 instructions)
 * Symbol   : `lua_getgccount`
 * Address  : 0x006687D0
 * Extent   : 0x006687D0 .. 0x006687E0 (16 bytes, 4 instructions)
 * Symbol   : `lua_version`
 * Address  : 0x006687E0
 * Extent   : 0x006687E0 .. 0x006687E8 (8 bytes, 2 instructions)
 * Symbol   : `lua_pushupvalues`
 * Address  : 0x006687E8
 * Extent   : 0x006687E8 .. 0x006688D0 (232 bytes, 58 instructions)
 * Symbol   : `lua_checkstack`
 * Address  : 0x006688D0
 * Extent   : 0x006688D0 .. 0x00668988 (184 bytes, 46 instructions)
 * Symbol   : `luaA_pushobject`
 * Address  : 0x00668988
 * Extent   : 0x00668988 .. 0x006689F8 (112 bytes, 28 instructions)
 * Symbol   : `lua_setgcthreshold`
 * Address  : 0x006689F8
 * Extent   : 0x006689F8 .. 0x00668A68 (112 bytes, 28 instructions)
 * Symbol   : `lua_newuserdata`
 * Address  : 0x00668A68
 * Extent   : 0x00668A68 .. 0x00668B00 (152 bytes, 38 instructions)
 * Symbol   : `lua_concat`
 * Address  : 0x00668B00
 * Extent   : 0x00668B00 .. 0x00668BF8 (248 bytes, 62 instructions)
 * Symbol   : `lua_pushlstring`
 * Address  : 0x00668BF8
 * Extent   : 0x00668BF8 .. 0x00668C9C (164 bytes, 41 instructions)
 * Symbol   : `lua_error`
 * Address  : 0x00668CA0
 * Extent   : 0x00668CA0 .. 0x00668CC8 (40 bytes, 10 instructions)
 * Symbol   : `lua_dump`
 * Address  : 0x00668CC8
 * Extent   : 0x00668CC8 .. 0x00668D58 (144 bytes, 36 instructions)
 * Symbol   : `lua_load`
 * Address  : 0x00668D58
 * Extent   : 0x00668D58 .. 0x00668DF8 (160 bytes, 40 instructions)
 * Symbol   : `lua_cpcall`
 * Address  : 0x00668DF8
 * Extent   : 0x00668DF8 .. 0x00668E4C (84 bytes, 21 instructions)
 * Symbol   : `lua_pushcclosure`
 * Address  : 0x00668E50
 * Extent   : 0x00668E50 .. 0x00668F60 (272 bytes, 68 instructions)
 * Symbol   : `f_Ccall`
 * Address  : 0x00668F60
 * Extent   : 0x00668F60 .. 0x00669060 (256 bytes, 64 instructions)
 * Symbol   : `f_call`
 * Address  : 0x00669060
 * Extent   : 0x00669060 .. 0x00669090 (48 bytes, 12 instructions)
 * Package  : NPUA80965 v01.00, at 0x006915FC .. 0x0069162C
 * Symbol   : `lua_call`
 * Address  : 0x00669090
 * Extent   : 0x00669090 .. 0x006690D0 (64 bytes, 16 instructions)
 * Symbol   : `lua_newtable`
 * Address  : 0x006690D0
 * Extent   : 0x006690D0 .. 0x0066915C (140 bytes, 35 instructions)
 * Symbol   : `lua_pushvfstring`
 * Address  : 0x00669160
 * Extent   : 0x00669160 .. 0x006691D8 (120 bytes, 30 instructions)
 * Symbol   : `lua_pushfstring`
 * Address  : 0x006691D8
 * Extent   : 0x006691D8 .. 0x00669264 (140 bytes, 35 instructions)
 * Symbol   : `lua_newthread`
 * Address  : 0x00669268
 * Extent   : 0x00669268 .. 0x006692EC (132 bytes, 33 instructions)
 * Symbol   : `lua_setupvalue`
 * Address  : 0x006692F0
 * Extent   : 0x006692F0 .. 0x00669448 (344 bytes, 86 instructions)
 * Symbol   : `lua_getupvalue`
 * Address  : 0x00669448
 * Extent   : 0x00669448 .. 0x006695A0 (344 bytes, 86 instructions)
 * Symbol   : `lua_next`
 * Address  : 0x006695A0
 * Extent   : 0x006695A0 .. 0x006696C8 (296 bytes, 74 instructions)
 * Symbol   : `lua_pcall`
 * Address  : 0x006696C8
 * Extent   : 0x006696C8 .. 0x006697E8 (288 bytes, 72 instructions)
 * Symbol   : `lua_setfenv`
 * Address  : 0x006697E8
 * Extent   : 0x006697E8 .. 0x006698E0 (248 bytes, 62 instructions)
 * Symbol   : `lua_setmetatable`
 * Address  : 0x006698E0
 * Extent   : 0x006698E0 .. 0x006699F8 (280 bytes, 70 instructions)
 * Symbol   : `lua_rawseti`
 * Address  : 0x006699F8
 * Extent   : 0x006699F8 .. 0x00669B08 (272 bytes, 68 instructions)
 * Symbol   : `lua_rawset`
 * Address  : 0x00669B08
 * Extent   : 0x00669B08 .. 0x00669C20 (280 bytes, 70 instructions)
 * Symbol   : `lua_settable`
 * Address  : 0x00669C20
 * Extent   : 0x00669C20 .. 0x00669D58 (312 bytes, 78 instructions)
 * Symbol   : `lua_getfenv`
 * Address  : 0x00669D58
 * Extent   : 0x00669D58 .. 0x00669E78 (288 bytes, 72 instructions)
 * Symbol   : `lua_rawgeti`
 * Address  : 0x00669E78
 * Extent   : 0x00669E78 .. 0x00669F58 (224 bytes, 56 instructions)
 * Symbol   : `lua_rawget`
 * Address  : 0x00669F58
 * Extent   : 0x00669F58 .. 0x0066A058 (256 bytes, 64 instructions)
 * Symbol   : `lua_gettable`
 * Address  : 0x0066A058
 * Extent   : 0x0066A058 .. 0x0066A160 (264 bytes, 66 instructions)
 * Symbol   : `lua_pushvalue`
 * Address  : 0x0066A160
 * Extent   : 0x0066A160 .. 0x0066A258 (248 bytes, 62 instructions)
 * Symbol   : `lua_replace`
 * Address  : 0x0066A258
 * Extent   : 0x0066A258 .. 0x0066A308 (176 bytes, 44 instructions)
 * Symbol   : `lua_insert`
 * Address  : 0x0066A308
 * Extent   : 0x0066A308 .. 0x0066A408 (256 bytes, 64 instructions)
 * Symbol   : `lua_remove`
 * Address  : 0x0066A408
 * Extent   : 0x0066A408 .. 0x0066A4F8 (240 bytes, 60 instructions)
 * Symbol   : `lua_topointer`
 * Address  : 0x0066A4F8
 * Extent   : 0x0066A4F8 .. 0x0066A6C0 (456 bytes, 114 instructions)
 * Symbol   : `lua_touserdata`
 * Address  : 0x0066A6C0
 * Extent   : 0x0066A6C0 .. 0x0066A7A0 (224 bytes, 56 instructions)
 * Symbol   : `lua_tocfunction`
 * Address  : 0x0066A7A0
 * Extent   : 0x0066A7A0 .. 0x0066A878 (216 bytes, 54 instructions)
 * Symbol   : `lua_tothread`
 * Address  : 0x0066A878
 * Extent   : 0x0066A878 .. 0x0066A940 (200 bytes, 50 instructions)
 * Symbol   : `lua_getmetatable`
 * Address  : 0x0066A940
 * Extent   : 0x0066A940 .. 0x0066AA50 (272 bytes, 68 instructions)
 * Symbol   : `lua_iscfunction`
 * Address  : 0x0066AA50
 * Extent   : 0x0066AA50 .. 0x0066AB40 (240 bytes, 60 instructions)
 * Symbol   : `lua_type`
 * Address  : 0x0066AB40
 * Extent   : 0x0066AB40 .. 0x0066AC00 (192 bytes, 48 instructions)
 * Symbol   : `lua_rawequal`
 * Address  : 0x0066AC00
 * Extent   : 0x0066AC00 .. 0x0066AD80 (384 bytes, 96 instructions)
 * Symbol   : `lua_isuserdata`
 * Address  : 0x0066AD80
 * Extent   : 0x0066AD80 .. 0x0066AE60 (224 bytes, 56 instructions)
 * Symbol   : `lua_isnumber`
 * Address  : 0x0066AE60
 * Extent   : 0x0066AE60 .. 0x0066AF68 (264 bytes, 66 instructions)
 * Symbol   : `lua_strlen`
 * Address  : 0x0066AF68
 * Extent   : 0x0066AF68 .. 0x0066B078 (272 bytes, 68 instructions)
 * Symbol   : `lua_tostring`
 * Address  : 0x0066B078
 * Extent   : 0x0066B078 .. 0x0066B228 (432 bytes, 108 instructions)
 * Symbol   : `lua_toboolean`
 * Address  : 0x0066B228
 * Extent   : 0x0066B228 .. 0x0066B308 (224 bytes, 56 instructions)
 * Symbol   : `lua_tonumber`
 * Address  : 0x0066B308
 * Extent   : 0x0066B308 .. 0x0066B408 (256 bytes, 64 instructions)
 * Symbol   : `lua_lessthan`
 * Address  : 0x0066B408
 * Extent   : 0x0066B408 .. 0x0066B590 (392 bytes, 98 instructions)
 * Symbol   : `lua_equal`
 * Address  : 0x0066B590
 * Extent   : 0x0066B590 .. 0x0066B738 (424 bytes, 106 instructions)
 * Symbol   : `lua_pushstring`
 * Address  : 0x0066B738
 * Extent   : 0x0066B738 .. 0x0066B838 (256 bytes, 64 instructions)
 * Symbol   : `lua_isstring`
 * Address  : 0x0066B838
 * Extent   : 0x0066B838 .. 0x0066B918 (224 bytes, 56 instructions)
 * Placed   : `lua_settop`, at 0x00668698 (disc)
 * Callee   : `luaC_collectgarbage`, at 0x00676910 (disc)
 * Callee   : `luaD_call`, at 0x006733A0 (disc) and 0x0069BC98 (package)
 * Callee   : `luaD_growstack`, at 0x00672130 (disc)
 * Callee   : `luaD_pcall`, at 0x00671F10 (disc)
 * Callee   : `luaD_protectedparser`, at 0x00671DA8 (disc)
 * Callee   : `luaE_newthread`, at 0x0067EBF0 (disc)
 * Callee   : `luaF_newCclosure`, at 0x00674EB0 (disc)
 * Callee   : `luaG_errormsg`, at 0x00670728 (disc)
 * Callee   : `luaH_get`, at 0x006835A0 (disc)
 * Callee   : `luaH_getnum`, at 0x006832A8 (disc)
 * Callee   : `luaH_new`, at 0x006833A8 (disc)
 * Callee   : `luaH_next`, at 0x00683900 (disc)
 * Callee   : `luaH_set`, at 0x006848E0 (disc)
 * Callee   : `luaH_setnum`, at 0x00684770 (disc)
 * Callee   : `luaO_pushvfstring`, at 0x00678CB0 (disc)
 * Callee   : `luaO_rawequalObj`, at 0x006788B0 (disc)
 * Callee   : `luaS_newlstr`, at 0x0067EFA8 (disc)
 * Callee   : `luaS_newudata`, at 0x0067EDA0 (disc)
 * Callee   : `luaU_dump`, at 0x006746F0 (disc)
 * Callee   : `luaV_concat`, at 0x00689158 (disc)
 * Callee   : `luaV_equalval`, at 0x00688EA0 (disc)
 * Callee   : `luaV_gettable`, at 0x00689A50 (disc)
 * Callee   : `luaV_lessthan`, at 0x00689D08 (disc)
 * Callee   : `luaV_settable`, at 0x00688AA0 (disc)
 * Callee   : `luaV_tonumber`, at 0x00688E08 (disc)
 * Callee   : `luaV_tostring`, at 0x00688D38 (disc)
 * Callee   : `luaZ_init`, at 0x0068BD08 (disc)
 * Callee   : `luaZ_lookahead`, at 0x0068BDA0 (disc)
 * Callee   : `strlen`, at 0x0081E9B8 (disc)
 * Global   : `luaT_typenames`, at 0x00840FC0 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008A9E14 (disc), the first of the file's 9 TOC entries
 * Data     : `.opd`, at 0x0087DB10 (disc), 528 bytes
 * Data     : `.rodata`, at 0x1002ABB0 (disc), 144 bytes
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O3 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 12,964 bytes of
 *            the 65 functions claimed are reproduced at their addresses;
 *            the file's descriptors, TOC entries, tables and constants and
 *            strings are the disc's, byte for byte.
 *            In the package too, `lua_gettop`, `lua_pushnumber`,
 *            `lua_pushlightuserdata`, `f_call`: the same source gives its
 *            bytes there.
 *
 * The proof
 * ---------
 * The file is compiled once, whole, and linked with each function at its
 * address, the file's data at the disc's and each string where the disc's
 * words hold it (docs/GATES.md, "A whole file and its data"):
 *
 *     python tools/verify_bodies.py --tsv gate.tsv lapi.c
 *
 * What is not claimed
 * -------------------
 * `lua_settop`: this source gives the disc's bytes at 0x00668698, and they
 * are not counted: config/package-to-disc.tsv pairs the function with one
 * of the package, where this source is not verified.
 */

/*
** $Id: lapi.c,v 1.235 2003/04/07 14:36:08 roberto Exp $
** Lua API
** See Copyright Notice in lua.h
*/


#include "lua/libc/assert.h"
#include "lua/libc/string.h"

#define lapi_c

#include "lua/lua.h"

#include "lua/lapi.h"
#include "lua/ldebug.h"
#include "lua/ldo.h"
#include "lua/lfunc.h"
#include "lua/lgc.h"
#include "lua/lmem.h"
#include "lua/lobject.h"
#include "lua/lstate.h"
#include "lua/lstring.h"
#include "lua/ltable.h"
#include "lua/ltm.h"
#include "lua/lundump.h"
#include "lua/lvm.h"


const char lua_ident[] =
  "$Lua: " LUA_VERSION " " LUA_COPYRIGHT " $\n"
  "$Authors: " LUA_AUTHORS " $\n"
  "$URL: www.lua.org $\n";



#ifndef api_check
#define api_check(L, o)		/*{ assert(o); }*/
#endif

#define api_checknelems(L, n)	api_check(L, (n) <= (L->top - L->base))

#define api_incr_top(L)   {api_check(L, L->top < L->ci->top); L->top++;}




static TObject *negindex (lua_State *L, int idx) {
  if (idx > LUA_REGISTRYINDEX) {
    api_check(L, idx != 0 && -idx <= L->top - L->base);
    return L->top+idx;
  }
  else switch (idx) {  /* pseudo-indices */
    case LUA_REGISTRYINDEX: return registry(L);
    case LUA_GLOBALSINDEX: return gt(L);
    default: {
      TObject *func = (L->base - 1);
      idx = LUA_GLOBALSINDEX - idx;
      lua_assert(iscfunction(func));
      return (idx <= clvalue(func)->c.nupvalues)
                ? &clvalue(func)->c.upvalue[idx-1]
                : NULL;
    }
  }
}


static TObject *luaA_index (lua_State *L, int idx) {
  if (idx > 0) {
    api_check(L, idx <= L->top - L->base);
    return L->base + idx - 1;
  }
  else {
    TObject *o = negindex(L, idx);
    api_check(L, o != NULL);
    return o;
  }
}


static TObject *luaA_indexAcceptable (lua_State *L, int idx) {
  if (idx > 0) {
    TObject *o = L->base+(idx-1);
    api_check(L, idx <= L->stack_last - L->base);
    if (o >= L->top) return NULL;
    else return o;
  }
  else
    return negindex(L, idx);
}


void luaA_pushobject (lua_State *L, const TObject *o) {
  setobj2s(L->top, o);
  incr_top(L);
}


LUA_API int lua_checkstack (lua_State *L, int size) {
  int res;
  lua_lock(L);
  if ((L->top - L->base + size) > LUA_MAXCSTACK)
    res = 0;  /* stack overflow */
  else {
    luaD_checkstack(L, size);
    if (L->ci->top < L->top + size)
      L->ci->top = L->top + size;
    res = 1;
  }
  lua_unlock(L);
  return res;
}


LUA_API void lua_xmove (lua_State *from, lua_State *to, int n) {
  int i;
  lua_lock(to);
  api_checknelems(from, n);
  from->top -= n;
  for (i = 0; i < n; i++) {
    setobj2s(to->top, from->top + i);
    api_incr_top(to);
  }
  lua_unlock(to);
}


LUA_API lua_CFunction lua_atpanic (lua_State *L, lua_CFunction panicf) {
  lua_CFunction old;
  lua_lock(L);
  old = G(L)->panic;
  G(L)->panic = panicf;
  lua_unlock(L);
  return old;
}


LUA_API lua_State *lua_newthread (lua_State *L) {
  lua_State *L1;
  lua_lock(L);
  luaC_checkGC(L);
  L1 = luaE_newthread(L);
  setthvalue(L->top, L1);
  api_incr_top(L);
  lua_unlock(L);
  lua_userstateopen(L1);
  return L1;
}



/*
** basic stack manipulation
*/


LUA_API int lua_gettop (lua_State *L) {
  return (L->top - L->base);
}


LUA_API void lua_settop (lua_State *L, int idx) {
  lua_lock(L);
  if (idx >= 0) {
    api_check(L, idx <= L->stack_last - L->base);
    while (L->top < L->base + idx)
      setnilvalue(L->top++);
    L->top = L->base + idx;
  }
  else {
    api_check(L, -(idx+1) <= (L->top - L->base));
    L->top += idx+1;  /* `subtract' index (index is negative) */
  }
  lua_unlock(L);
}


LUA_API void lua_remove (lua_State *L, int idx) {
  StkId p;
  lua_lock(L);
  p = luaA_index(L, idx);
  while (++p < L->top) setobjs2s(p-1, p);
  L->top--;
  lua_unlock(L);
}


LUA_API void lua_insert (lua_State *L, int idx) {
  StkId p;
  StkId q;
  lua_lock(L);
  p = luaA_index(L, idx);
  for (q = L->top; q>p; q--) setobjs2s(q, q-1);
  setobjs2s(p, L->top);
  lua_unlock(L);
}


LUA_API void lua_replace (lua_State *L, int idx) {
  lua_lock(L);
  api_checknelems(L, 1);
  setobj(luaA_index(L, idx), L->top - 1);  /* write barrier */
  L->top--;
  lua_unlock(L);
}


LUA_API void lua_pushvalue (lua_State *L, int idx) {
  lua_lock(L);
  setobj2s(L->top, luaA_index(L, idx));
  api_incr_top(L);
  lua_unlock(L);
}



/*
** access functions (stack -> C)
*/


LUA_API int lua_type (lua_State *L, int idx) {
  StkId o = luaA_indexAcceptable(L, idx);
  return (o == NULL) ? LUA_TNONE : ttype(o);
}


LUA_API const char *lua_typename (lua_State *L, int t) {
  UNUSED(L);
  return (t == LUA_TNONE) ? "no value" : luaT_typenames[t];
}


LUA_API int lua_iscfunction (lua_State *L, int idx) {
  StkId o = luaA_indexAcceptable(L, idx);
  return (o == NULL) ? 0 : iscfunction(o);
}


LUA_API int lua_isnumber (lua_State *L, int idx) {
  TObject n;
  const TObject *o = luaA_indexAcceptable(L, idx);
  return (o != NULL && tonumber(o, &n));
}


LUA_API int lua_isstring (lua_State *L, int idx) {
  int t = lua_type(L, idx);
  return (t == LUA_TSTRING || t == LUA_TNUMBER);
}


LUA_API int lua_isuserdata (lua_State *L, int idx) {
  const TObject *o = luaA_indexAcceptable(L, idx);
  return (o != NULL && (ttisuserdata(o) || ttislightuserdata(o)));
}


LUA_API int lua_rawequal (lua_State *L, int index1, int index2) {
  StkId o1 = luaA_indexAcceptable(L, index1);
  StkId o2 = luaA_indexAcceptable(L, index2);
  return (o1 == NULL || o2 == NULL) ? 0  /* index out of range */
                                    : luaO_rawequalObj(o1, o2);
}


LUA_API int lua_equal (lua_State *L, int index1, int index2) {
  StkId o1, o2;
  int i;
  lua_lock(L);  /* may call tag method */
  o1 = luaA_indexAcceptable(L, index1);
  o2 = luaA_indexAcceptable(L, index2);
  i = (o1 == NULL || o2 == NULL) ? 0  /* index out of range */
                                 : equalobj(L, o1, o2);
  lua_unlock(L);
  return i;
}


LUA_API int lua_lessthan (lua_State *L, int index1, int index2) {
  StkId o1, o2;
  int i;
  lua_lock(L);  /* may call tag method */
  o1 = luaA_indexAcceptable(L, index1);
  o2 = luaA_indexAcceptable(L, index2);
  i = (o1 == NULL || o2 == NULL) ? 0  /* index out-of-range */
                                 : luaV_lessthan(L, o1, o2);
  lua_unlock(L);
  return i;
}



LUA_API lua_Number lua_tonumber (lua_State *L, int idx) {
  TObject n;
  const TObject *o = luaA_indexAcceptable(L, idx);
  if (o != NULL && tonumber(o, &n))
    return nvalue(o);
  else
    return 0;
}


LUA_API int lua_toboolean (lua_State *L, int idx) {
  const TObject *o = luaA_indexAcceptable(L, idx);
  return (o != NULL) && !l_isfalse(o);
}


LUA_API const char *lua_tostring (lua_State *L, int idx) {
  StkId o = luaA_indexAcceptable(L, idx);
  if (o == NULL)
    return NULL;
  else if (ttisstring(o))
    return svalue(o);
  else {
    const char *s;
    lua_lock(L);  /* `luaV_tostring' may create a new string */
    s = (luaV_tostring(L, o) ? svalue(o) : NULL);
    luaC_checkGC(L);
    lua_unlock(L);
    return s;
  }
}


LUA_API size_t lua_strlen (lua_State *L, int idx) {
  StkId o = luaA_indexAcceptable(L, idx);
  if (o == NULL)
    return 0;
  else if (ttisstring(o))
    return tsvalue(o)->tsv.len;
  else {
    size_t l;
    lua_lock(L);  /* `luaV_tostring' may create a new string */
    l = (luaV_tostring(L, o) ? tsvalue(o)->tsv.len : 0);
    lua_unlock(L);
    return l;
  }
}


LUA_API lua_CFunction lua_tocfunction (lua_State *L, int idx) {
  StkId o = luaA_indexAcceptable(L, idx);
  return (o == NULL || !iscfunction(o)) ? NULL : clvalue(o)->c.f;
}


LUA_API void *lua_touserdata (lua_State *L, int idx) {
  StkId o = luaA_indexAcceptable(L, idx);
  if (o == NULL) return NULL;
  switch (ttype(o)) {
    case LUA_TUSERDATA: return (uvalue(o) + 1);
    case LUA_TLIGHTUSERDATA: return pvalue(o);
    default: return NULL;
  }
}


LUA_API lua_State *lua_tothread (lua_State *L, int idx) {
  StkId o = luaA_indexAcceptable(L, idx);
  return (o == NULL || !ttisthread(o)) ? NULL : thvalue(o);
}


LUA_API const void *lua_topointer (lua_State *L, int idx) {
  StkId o = luaA_indexAcceptable(L, idx);
  if (o == NULL) return NULL;
  else {
    switch (ttype(o)) {
      case LUA_TTABLE: return hvalue(o);
      case LUA_TFUNCTION: return clvalue(o);
      case LUA_TTHREAD: return thvalue(o);
      case LUA_TUSERDATA:
      case LUA_TLIGHTUSERDATA:
        return lua_touserdata(L, idx);
      default: return NULL;
    }
  }
}



/*
** push functions (C -> stack)
*/


LUA_API void lua_pushnil (lua_State *L) {
  lua_lock(L);
  setnilvalue(L->top);
  api_incr_top(L);
  lua_unlock(L);
}


LUA_API void lua_pushnumber (lua_State *L, lua_Number n) {
  lua_lock(L);
  setnvalue(L->top, n);
  api_incr_top(L);
  lua_unlock(L);
}


LUA_API void lua_pushlstring (lua_State *L, const char *s, size_t len) {
  lua_lock(L);
  luaC_checkGC(L);
  setsvalue2s(L->top, luaS_newlstr(L, s, len));
  api_incr_top(L);
  lua_unlock(L);
}


LUA_API void lua_pushstring (lua_State *L, const char *s) {
  if (s == NULL)
    lua_pushnil(L);
  else
    lua_pushlstring(L, s, strlen(s));
}


LUA_API const char *lua_pushvfstring (lua_State *L, const char *fmt,
                                      va_list argp) {
  const char *ret;
  lua_lock(L);
  luaC_checkGC(L);
  ret = luaO_pushvfstring(L, fmt, argp);
  lua_unlock(L);
  return ret;
}


LUA_API const char *lua_pushfstring (lua_State *L, const char *fmt, ...) {
  const char *ret;
  va_list argp;
  lua_lock(L);
  luaC_checkGC(L);
  va_start(argp, fmt);
  ret = luaO_pushvfstring(L, fmt, argp);
  va_end(argp);
  lua_unlock(L);
  return ret;
}


LUA_API void lua_pushcclosure (lua_State *L, lua_CFunction fn, int n) {
  Closure *cl;
  lua_lock(L);
  luaC_checkGC(L);
  api_checknelems(L, n);
  cl = luaF_newCclosure(L, n);
  cl->c.f = fn;
  L->top -= n;
  while (n--)
    setobj2n(&cl->c.upvalue[n], L->top+n);
  setclvalue(L->top, cl);
  api_incr_top(L);
  lua_unlock(L);
}


LUA_API void lua_pushboolean (lua_State *L, int b) {
  lua_lock(L);
  setbvalue(L->top, (b != 0));  /* ensure that true is 1 */
  api_incr_top(L);
  lua_unlock(L);
}


LUA_API void lua_pushlightuserdata (lua_State *L, void *p) {
  lua_lock(L);
  setpvalue(L->top, p);
  api_incr_top(L);
  lua_unlock(L);
}



/*
** get functions (Lua -> stack)
*/


LUA_API void lua_gettable (lua_State *L, int idx) {
  StkId t;
  lua_lock(L);
  t = luaA_index(L, idx);
  setobj2s(L->top - 1, luaV_gettable(L, t, L->top - 1, 0));
  lua_unlock(L);
}


LUA_API void lua_rawget (lua_State *L, int idx) {
  StkId t;
  lua_lock(L);
  t = luaA_index(L, idx);
  api_check(L, ttistable(t));
  setobj2s(L->top - 1, luaH_get(hvalue(t), L->top - 1));
  lua_unlock(L);
}


LUA_API void lua_rawgeti (lua_State *L, int idx, int n) {
  StkId o;
  lua_lock(L);
  o = luaA_index(L, idx);
  api_check(L, ttistable(o));
  setobj2s(L->top, luaH_getnum(hvalue(o), n));
  api_incr_top(L);
  lua_unlock(L);
}


LUA_API void lua_newtable (lua_State *L) {
  lua_lock(L);
  luaC_checkGC(L);
  sethvalue(L->top, luaH_new(L, 0, 0));
  api_incr_top(L);
  lua_unlock(L);
}


LUA_API int lua_getmetatable (lua_State *L, int objindex) {
  const TObject *obj;
  Table *mt = NULL;
  int res;
  lua_lock(L);
  obj = luaA_indexAcceptable(L, objindex);
  if (obj != NULL) {
    switch (ttype(obj)) {
      case LUA_TTABLE:
        mt = hvalue(obj)->metatable;
        break;
      case LUA_TUSERDATA:
        mt = uvalue(obj)->uv.metatable;
        break;
    }
  }
  if (mt == NULL || mt == hvalue(defaultmeta(L)))
    res = 0;
  else {
    sethvalue(L->top, mt);
    api_incr_top(L);
    res = 1;
  }
  lua_unlock(L);
  return res;
}


LUA_API void lua_getfenv (lua_State *L, int idx) {
  StkId o;
  lua_lock(L);
  o = luaA_index(L, idx);
  setobj2s(L->top, isLfunction(o) ? &clvalue(o)->l.g : gt(L));
  api_incr_top(L);
  lua_unlock(L);
}


/*
** set functions (stack -> Lua)
*/


LUA_API void lua_settable (lua_State *L, int idx) {
  StkId t;
  lua_lock(L);
  api_checknelems(L, 2);
  t = luaA_index(L, idx);
  luaV_settable(L, t, L->top - 2, L->top - 1);
  L->top -= 2;  /* pop index and value */
  lua_unlock(L);
}


LUA_API void lua_rawset (lua_State *L, int idx) {
  StkId t;
  lua_lock(L);
  api_checknelems(L, 2);
  t = luaA_index(L, idx);
  api_check(L, ttistable(t));
  setobj2t(luaH_set(L, hvalue(t), L->top-2), L->top-1);  /* write barrier */
  L->top -= 2;
  lua_unlock(L);
}


LUA_API void lua_rawseti (lua_State *L, int idx, int n) {
  StkId o;
  lua_lock(L);
  api_checknelems(L, 1);
  o = luaA_index(L, idx);
  api_check(L, ttistable(o));
  setobj2t(luaH_setnum(L, hvalue(o), n), L->top-1);  /* write barrier */
  L->top--;
  lua_unlock(L);
}


LUA_API int lua_setmetatable (lua_State *L, int objindex) {
  TObject *obj, *mt;
  int res = 1;
  lua_lock(L);
  api_checknelems(L, 1);
  obj = luaA_index(L, objindex);
  mt = (!ttisnil(L->top - 1)) ? L->top - 1 : defaultmeta(L);
  api_check(L, ttistable(mt));
  switch (ttype(obj)) {
    case LUA_TTABLE: {
      hvalue(obj)->metatable = hvalue(mt);  /* write barrier */
      break;
    }
    case LUA_TUSERDATA: {
      uvalue(obj)->uv.metatable = hvalue(mt);  /* write barrier */
      break;
    }
    default: {
      res = 0;  /* cannot set */
      break;
    }
  }
  L->top--;
  lua_unlock(L);
  return res;
}


LUA_API int lua_setfenv (lua_State *L, int idx) {
  StkId o;
  int res = 0;
  lua_lock(L);
  api_checknelems(L, 1);
  o = luaA_index(L, idx);
  L->top--;
  api_check(L, ttistable(L->top));
  if (isLfunction(o)) {
    res = 1;
    clvalue(o)->l.g = *(L->top);
  }
  lua_unlock(L);
  return res;
}


/*
** `load' and `call' functions (run Lua code)
*/

LUA_API void lua_call (lua_State *L, int nargs, int nresults) {
  StkId func;
  lua_lock(L);
  api_checknelems(L, nargs+1);
  func = L->top - (nargs+1);
  luaD_call(L, func, nresults);
  lua_unlock(L);
}



/*
** Execute a protected call.
*/
struct CallS {  /* data to `f_call' */
  StkId func;
  int nresults;
};


static void f_call (lua_State *L, void *ud) {
  struct CallS *c = cast(struct CallS *, ud);
  luaD_call(L, c->func, c->nresults);
}



LUA_API int lua_pcall (lua_State *L, int nargs, int nresults, int errfunc) {
  struct CallS c;
  int status;
  ptrdiff_t func;
  lua_lock(L);
  func = (errfunc == 0) ? 0 : savestack(L, luaA_index(L, errfunc));
  c.func = L->top - (nargs+1);  /* function to be called */
  c.nresults = nresults;
  status = luaD_pcall(L, f_call, &c, savestack(L, c.func), func);
  lua_unlock(L);
  return status;
}


/*
** Execute a protected C call.
*/
struct CCallS {  /* data to `f_Ccall' */
  lua_CFunction func;
  void *ud;
};


static void f_Ccall (lua_State *L, void *ud) {
  struct CCallS *c = cast(struct CCallS *, ud);
  Closure *cl;
  cl = luaF_newCclosure(L, 0);
  cl->c.f = c->func;
  setclvalue(L->top, cl);  /* push function */
  incr_top(L);
  setpvalue(L->top, c->ud);  /* push only argument */
  incr_top(L);
  luaD_call(L, L->top - 2, 0);
}


LUA_API int lua_cpcall (lua_State *L, lua_CFunction func, void *ud) {
  struct CCallS c;
  int status;
  lua_lock(L);
  c.func = func;
  c.ud = ud;
  status = luaD_pcall(L, f_Ccall, &c, savestack(L, L->top), 0);
  lua_unlock(L);
  return status;
}


LUA_API int lua_load (lua_State *L, lua_Chunkreader reader, void *data,
                      const char *chunkname) {
  ZIO z;
  int status;
  int c;
  lua_lock(L);
  if (!chunkname) chunkname = "?";
  luaZ_init(&z, reader, data, chunkname);
  c = luaZ_lookahead(&z);
  status = luaD_protectedparser(L, &z, (c == LUA_SIGNATURE[0]));
  lua_unlock(L);
  return status;
}


LUA_API int lua_dump (lua_State *L, lua_Chunkwriter writer, void *data) {
  int status;
  TObject *o;
  lua_lock(L);
  api_checknelems(L, 1);
  o = L->top - 1;
  if (isLfunction(o) && clvalue(o)->l.nupvalues == 0) {
    luaU_dump(L, clvalue(o)->l.p, writer, data);
    status = 1;
  }
  else
    status = 0;
  lua_unlock(L);
  return status;
}


/*
** Garbage-collection functions
*/

/* GC values are expressed in Kbytes: #bytes/2^10 */
#define GCscalel(x)		((x)>>10)
#define GCscale(x)		(cast(int, GCscalel(x)))
#define GCunscale(x)		(cast(lu_mem, x)<<10)

LUA_API int lua_getgcthreshold (lua_State *L) {
  int threshold;
  lua_lock(L);
  threshold = GCscale(G(L)->GCthreshold);
  lua_unlock(L);
  return threshold;
}

LUA_API int lua_getgccount (lua_State *L) {
  int count;
  lua_lock(L);
  count = GCscale(G(L)->nblocks);
  lua_unlock(L);
  return count;
}

LUA_API void lua_setgcthreshold (lua_State *L, int newthreshold) {
  lua_lock(L);
  if (cast(lu_mem, newthreshold) > GCscalel(MAX_LUMEM))
    G(L)->GCthreshold = MAX_LUMEM;
  else
    G(L)->GCthreshold = GCunscale(newthreshold);
  luaC_checkGC(L);
  lua_unlock(L);
}


/*
** miscellaneous functions
*/


LUA_API const char *lua_version (void) {
  return LUA_VERSION;
}


LUA_API int lua_error (lua_State *L) {
  lua_lock(L);
  api_checknelems(L, 1);
  luaG_errormsg(L);
  lua_unlock(L);
  return 0;  /* to avoid warnings */
}


LUA_API int lua_next (lua_State *L, int idx) {
  StkId t;
  int more;
  lua_lock(L);
  t = luaA_index(L, idx);
  api_check(L, ttistable(t));
  more = luaH_next(L, hvalue(t), L->top - 1);
  if (more) {
    api_incr_top(L);
  }
  else  /* no more elements */
    L->top -= 1;  /* remove key */
  lua_unlock(L);
  return more;
}


LUA_API void lua_concat (lua_State *L, int n) {
  lua_lock(L);
  luaC_checkGC(L);
  api_checknelems(L, n);
  if (n >= 2) {
    luaV_concat(L, n, L->top - L->base - 1);
    L->top -= (n-1);
  }
  else if (n == 0) {  /* push empty string */
    setsvalue2s(L->top, luaS_newlstr(L, NULL, 0));
    api_incr_top(L);
  }
  /* else n == 1; nothing to do */
  lua_unlock(L);
}


LUA_API void *lua_newuserdata (lua_State *L, size_t size) {
  Udata *u;
  lua_lock(L);
  luaC_checkGC(L);
  u = luaS_newudata(L, size);
  setuvalue(L->top, u);
  api_incr_top(L);
  lua_unlock(L);
  return u + 1;
}


LUA_API int lua_pushupvalues (lua_State *L) {
  Closure *func;
  int n, i;
  lua_lock(L);
  api_check(L, iscfunction(L->base - 1));
  func = clvalue(L->base - 1);
  n = func->c.nupvalues;
  luaD_checkstack(L, n + LUA_MINSTACK);
  for (i=0; i<n; i++) {
    setobj2s(L->top, &func->c.upvalue[i]);
    L->top++;
  }
  lua_unlock(L);
  return n;
}


static const char *aux_upvalue (lua_State *L, int funcindex, int n,
                                TObject **val) {
  Closure *f;
  StkId fi = luaA_index(L, funcindex);
  if (!ttisfunction(fi)) return NULL;
  f = clvalue(fi);
  if (f->c.isC) {
    if (n > f->c.nupvalues) return NULL;
    *val = &f->c.upvalue[n-1];
    return "";
  }
  else {
    Proto *p = f->l.p;
    if (n > p->sizeupvalues) return NULL;
    *val = f->l.upvals[n-1]->v;
    return getstr(p->upvalues[n-1]);
  }
}


LUA_API const char *lua_getupvalue (lua_State *L, int funcindex, int n) {
  const char *name;
  TObject *val;
  lua_lock(L);
  name = aux_upvalue(L, funcindex, n, &val);
  if (name) {
    setobj2s(L->top, val);
    api_incr_top(L);
  }
  lua_unlock(L);
  return name;
}


LUA_API const char *lua_setupvalue (lua_State *L, int funcindex, int n) {
  const char *name;
  TObject *val;
  lua_lock(L);
  api_checknelems(L, 1);
  name = aux_upvalue(L, funcindex, n, &val);
  if (name) {
    L->top--;
    setobj(val, L->top);  /* write barrier */
  }
  lua_unlock(L);
  return name;
}

