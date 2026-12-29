/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * lauxlib.c of Lua 5.0.2, the script engine of the game: the helpers of the
 * libraries.  Its 37 functions, with their names, are those of the public
 * source; what differs from it is in docs/LUA.md.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `luaL_buffinit`
 * Address  : 0x0066B918
 * Extent   : 0x0066B918 .. 0x0066B930 (24 bytes, 6 instructions)
 * Symbol   : `getS`
 * Address  : 0x0066B930
 * Extent   : 0x0066B930 .. 0x0066B958 (40 bytes, 10 instructions)
 * Symbol   : `callalert`
 * Address  : 0x0066B958
 * Extent   : 0x0066B958 .. 0x0066BA38 (224 bytes, 56 instructions)
 * Symbol   : `lua_dobuffer`
 * Address  : 0x0066BA38
 * Extent   : 0x0066BA38 .. 0x0066BABC (132 bytes, 33 instructions)
 * Symbol   : `luaL_loadbuffer`
 * Address  : 0x0066BAC0
 * Extent   : 0x0066BAC0 .. 0x0066BAF8 (56 bytes, 14 instructions)
 * Symbol   : `getF`
 * Address  : 0x0066BAF8
 * Extent   : 0x0066BAF8 .. 0x0066BB80 (136 bytes, 34 instructions)
 * Symbol   : `luaL_unref`
 * Address  : 0x0066BB80
 * Extent   : 0x0066BB80 .. 0x0066BC70 (240 bytes, 60 instructions)
 * Symbol   : `luaL_getmetatable`
 * Address  : 0x0066BC70
 * Extent   : 0x0066BC70 .. 0x0066BCB0 (64 bytes, 16 instructions)
 * Symbol   : `getsizes`
 * Address  : 0x0066BCB0
 * Extent   : 0x0066BCB0 .. 0x0066BD98 (232 bytes, 58 instructions)
 * Symbol   : `luaL_newmetatable`
 * Address  : 0x0066BD98
 * Extent   : 0x0066BD98 .. 0x0066BE84 (236 bytes, 59 instructions)
 * Symbol   : `luaL_openlib`
 * Address  : 0x0066BE88
 * Extent   : 0x0066BE88 .. 0x0066C050 (456 bytes, 114 instructions)
 * Symbol   : `luaL_getmetafield`
 * Address  : 0x0066C050
 * Extent   : 0x0066C050 .. 0x0066C138 (232 bytes, 58 instructions)
 * Symbol   : `luaL_callmeta`
 * Address  : 0x0066C138
 * Extent   : 0x0066C138 .. 0x0066C1E8 (176 bytes, 44 instructions)
 * Symbol   : `luaL_findstring`
 * Address  : 0x0066C1E8
 * Extent   : 0x0066C1E8 .. 0x0066C298 (176 bytes, 44 instructions)
 * Symbol   : `luaL_checkudata`
 * Address  : 0x0066C298
 * Extent   : 0x0066C298 .. 0x0066C3B0 (280 bytes, 70 instructions)
 * Symbol   : `luaL_where`
 * Address  : 0x0066C3B0
 * Extent   : 0x0066C3B0 .. 0x0066C468 (184 bytes, 46 instructions)
 * Symbol   : `luaL_pushresult`
 * Address  : 0x0066C468
 * Extent   : 0x0066C468 .. 0x0066C520 (184 bytes, 46 instructions)
 * Symbol   : `lua_dostring`
 * Address  : 0x0066C520
 * Extent   : 0x0066C520 .. 0x0066C5BC (156 bytes, 39 instructions)
 * Symbol   : `luaL_addvalue`
 * Address  : 0x0066C768
 * Extent   : 0x0066C768 .. 0x0066C918 (432 bytes, 108 instructions)
 * Symbol   : `luaL_prepbuffer`
 * Address  : 0x0066C918
 * Extent   : 0x0066C918 .. 0x0066CA48 (304 bytes, 76 instructions)
 * Symbol   : `luaL_addstring`
 * Address  : 0x0066CA48
 * Extent   : 0x0066CA48 .. 0x0066CBF8 (432 bytes, 108 instructions)
 * Symbol   : `luaL_error`
 * Address  : 0x0066CBF8
 * Extent   : 0x0066CBF8 .. 0x0066CD00 (264 bytes, 66 instructions)
 * Symbol   : `luaL_checkstack`
 * Address  : 0x0066CD00
 * Extent   : 0x0066CD00 .. 0x0066CD70 (112 bytes, 28 instructions)
 * Symbol   : `luaL_argerror`
 * Address  : 0x0066CD70
 * Extent   : 0x0066CD70 .. 0x0066CE78 (264 bytes, 66 instructions)
 * Symbol   : `luaL_checkany`
 * Address  : 0x0066CE78
 * Extent   : 0x0066CE78 .. 0x0066CEE8 (112 bytes, 28 instructions)
 * Symbol   : `luaL_typerror`
 * Address  : 0x0066CEE8
 * Extent   : 0x0066CEE8 .. 0x0066CF64 (124 bytes, 31 instructions)
 * Symbol   : `luaL_checknumber`
 * Address  : 0x0066CF68
 * Extent   : 0x0066CF68 .. 0x0066D060 (248 bytes, 62 instructions)
 * Symbol   : `luaL_setn`
 * Address  : 0x0066D060
 * Extent   : 0x0066D060 .. 0x0066D318 (696 bytes, 174 instructions)
 * Symbol   : `luaL_getn`
 * Address  : 0x0066D318
 * Extent   : 0x0066D318 .. 0x0066D5D0 (696 bytes, 174 instructions)
 * Symbol   : `luaL_ref`
 * Address  : 0x0066D5D0
 * Extent   : 0x0066D5D0 .. 0x0066D728 (344 bytes, 86 instructions)
 * Symbol   : `luaL_checklstring`
 * Address  : 0x0066D728
 * Extent   : 0x0066D728 .. 0x0066D80C (228 bytes, 57 instructions)
 * Symbol   : `luaL_loadfile`
 * Address  : 0x0066D810
 * Extent   : 0x0066D810 .. 0x0066DA60 (592 bytes, 148 instructions)
 * Symbol   : `lua_dofile`
 * Address  : 0x0066DA60
 * Extent   : 0x0066DA60 .. 0x0066DAD0 (112 bytes, 28 instructions)
 * Symbol   : `luaL_checktype`
 * Address  : 0x0066DAD0
 * Extent   : 0x0066DAD0 .. 0x0066DB98 (200 bytes, 50 instructions)
 * Symbol   : `luaL_optnumber`
 * Address  : 0x0066DB98
 * Extent   : 0x0066DB98 .. 0x0066DCB0 (280 bytes, 70 instructions)
 * Symbol   : `luaL_optlstring`
 * Address  : 0x0066DCB0
 * Extent   : 0x0066DCB0 .. 0x0066DE20 (368 bytes, 92 instructions)
 * Placed   : `luaL_addlstring`, at 0x0066C5C0 (disc)
 * Callee   : `fclose`, at 0x008148D0 (disc)
 * Callee   : `feof`, at 0x00814B58 (disc)
 * Callee   : `ferror`, at 0x00814BB8 (disc)
 * Callee   : `fopen`, at 0x008150C8 (disc)
 * Callee   : `fprintf`, at 0x008151C8 (disc)
 * Callee   : `fread`, at 0x008155E0 (disc)
 * Callee   : `getc`, at 0x00815C40 (disc)
 * Callee   : `lua_call`, at 0x00669090 (disc)
 * Callee   : `lua_checkstack`, at 0x006688D0 (disc)
 * Callee   : `lua_concat`, at 0x00668B00 (disc)
 * Callee   : `lua_error`, at 0x00668CA0 (disc)
 * Callee   : `lua_getinfo`, at 0x006715B8 (disc)
 * Callee   : `lua_getmetatable`, at 0x0066A940 (disc)
 * Callee   : `lua_getstack`, at 0x006700E8 (disc)
 * Callee   : `lua_gettable`, at 0x0066A058 (disc)
 * Callee   : `lua_gettop`, at 0x00668680 (disc)
 * Callee   : `lua_insert`, at 0x0066A308 (disc)
 * Callee   : `lua_isnumber`, at 0x0066AE60 (disc)
 * Callee   : `lua_load`, at 0x00668D58 (disc)
 * Callee   : `lua_newtable`, at 0x006690D0 (disc)
 * Callee   : `lua_pcall`, at 0x006696C8 (disc)
 * Callee   : `lua_pushcclosure`, at 0x00668E50 (disc)
 * Callee   : `lua_pushfstring`, at 0x006691D8 (disc)
 * Callee   : `lua_pushlstring`, at 0x00668BF8 (disc)
 * Callee   : `lua_pushnumber`, at 0x00668750 (disc)
 * Callee   : `lua_pushstring`, at 0x0066B738 (disc)
 * Callee   : `lua_pushvalue`, at 0x0066A160 (disc)
 * Callee   : `lua_pushvfstring`, at 0x00669160 (disc)
 * Callee   : `lua_rawget`, at 0x00669F58 (disc)
 * Callee   : `lua_rawgeti`, at 0x00669E78 (disc)
 * Callee   : `lua_rawset`, at 0x00669B08 (disc)
 * Callee   : `lua_rawseti`, at 0x006699F8 (disc)
 * Callee   : `lua_remove`, at 0x0066A408 (disc)
 * Callee   : `lua_setmetatable`, at 0x006698E0 (disc)
 * Callee   : `lua_settable`, at 0x00669C20 (disc)
 * Callee   : `lua_settop`, at 0x00668698 (disc)
 * Callee   : `lua_strlen`, at 0x0066AF68 (disc)
 * Callee   : `lua_tonumber`, at 0x0066B308 (disc)
 * Callee   : `lua_tostring`, at 0x0066B078 (disc)
 * Callee   : `lua_touserdata`, at 0x0066A6C0 (disc)
 * Callee   : `lua_type`, at 0x0066AB40 (disc)
 * Callee   : `lua_typename`, at 0x00668700 (disc)
 * Callee   : `memcpy`, at 0x0081A9A8 (disc)
 * Callee   : `strcmp`, at 0x0081E3B0 (disc)
 * Callee   : `strerror`, at 0x0081E958 (disc)
 * Callee   : `strlen`, at 0x0081E9B8 (disc)
 * Callee   : `sub_8144E0`, at 0x008144E0 (disc)
 * Callee   : `text.callalert`, at 0x0066B958 (disc)
 * Callee   : `text.getsizes`, at 0x0066BCB0 (disc)
 * Callee   : `ungetc`, at 0x0081F698 (disc)
 * Global   : `g_10143D60`, at 0x10143D60 (disc)
 * Global   : `g_10143DC8`, at 0x10143DC8 (disc)
 * Global   : `g_10143E98`, at 0x10143E98 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008A9E38 (disc), the first of the file's 26 TOC entries
 * Data     : `.opd`, at 0x0087DD20 (disc), 296 bytes
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O3 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 9,036 bytes of
 *            the 36 functions claimed are reproduced at their addresses;
 *            the file's descriptors, TOC entries and strings are the
 *            disc's, byte for byte.
 *
 * The proof
 * ---------
 * The file is compiled once, whole, and linked with each function at its
 * address, the file's data at the disc's and each string where the disc's
 * words hold it (docs/GATES.md, "A whole file and its data"):
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv lauxlib.c
 *
 * What is not claimed
 * -------------------
 * `luaL_addlstring`: this source gives the disc's bytes at 0x0066C5C0, and
 * they are not counted: config/package-to-disc.tsv pairs the function with
 * one of the package, where this source is not verified.
 */

/*
** $Id: lauxlib.c,v 1.100 2003/04/07 14:35:00 roberto Exp $
** Auxiliary functions for building Lua libraries
** See Copyright Notice in lua.h
*/


#include "lua/libc/ctype.h"
#include "lua/libc/errno.h"
#include "lua/libc/stdarg.h"
#include "lua/libc/stdio.h"
#include "lua/libc/string.h"


/* This file uses only the official API of Lua.
** Any function declared here could be written as an application function.
*/

#define lauxlib_c

#include "lua/lua.h"

#include "lua/lauxlib.h"


/* number of prereserved references (for internal use) */
#define RESERVED_REFS	2

/* reserved references */
#define FREELIST_REF	1	/* free list of references */
#define ARRAYSIZE_REF	2	/* array sizes */


/* convert a stack index to positive */
#define abs_index(L, i)		((i) > 0 || (i) <= LUA_REGISTRYINDEX ? (i) : \
					lua_gettop(L) + (i) + 1)


/*
** {======================================================
** Error-report functions
** =======================================================
*/


LUALIB_API int luaL_argerror (lua_State *L, int narg, const char *extramsg) {
  lua_Debug ar;
  lua_getstack(L, 0, &ar);
  lua_getinfo(L, "n", &ar);
  if (strcmp(ar.namewhat, "method") == 0) {
    narg--;  /* do not count `self' */
    if (narg == 0)  /* error is in the self argument itself? */
      return luaL_error(L, "calling `%s' on bad self (%s)", ar.name, extramsg);
  }
  if (ar.name == NULL)
    ar.name = "?";
  return luaL_error(L, "bad argument #%d to `%s' (%s)",
                        narg, ar.name, extramsg);
}


LUALIB_API int luaL_typerror (lua_State *L, int narg, const char *tname) {
  const char *msg = lua_pushfstring(L, "%s expected, got %s",
                                    tname, lua_typename(L, lua_type(L,narg)));
  return luaL_argerror(L, narg, msg);
}


static void tag_error (lua_State *L, int narg, int tag) {
  luaL_typerror(L, narg, lua_typename(L, tag)); 
}


LUALIB_API void luaL_where (lua_State *L, int level) {
  lua_Debug ar;
  if (lua_getstack(L, level, &ar)) {  /* check function at level */
    lua_getinfo(L, "Snl", &ar);  /* get info about it */
    if (ar.currentline > 0) {  /* is there info? */
      lua_pushfstring(L, "%s:%d: ", ar.short_src, ar.currentline);
      return;
    }
  }
  lua_pushliteral(L, "");  /* else, no information available... */
}


LUALIB_API int luaL_error (lua_State *L, const char *fmt, ...) {
  va_list argp;
  va_start(argp, fmt);
  luaL_where(L, 1);
  lua_pushvfstring(L, fmt, argp);
  va_end(argp);
  lua_concat(L, 2);
  return lua_error(L);
}

/* }====================================================== */


LUALIB_API int luaL_findstring (const char *name, const char *const list[]) {
  int i;
  for (i=0; list[i]; i++)
    if (strcmp(list[i], name) == 0)
      return i;
  return -1;  /* name not found */
}


LUALIB_API int luaL_newmetatable (lua_State *L, const char *tname) {
  lua_pushstring(L, tname);
  lua_rawget(L, LUA_REGISTRYINDEX);  /* get registry.name */
  if (!lua_isnil(L, -1))  /* name already in use? */
    return 0;  /* leave previous value on top, but return 0 */
  lua_pop(L, 1);
  lua_newtable(L);  /* create metatable */
  lua_pushstring(L, tname);
  lua_pushvalue(L, -2);
  lua_rawset(L, LUA_REGISTRYINDEX);  /* registry.name = metatable */
  lua_pushvalue(L, -1);
  lua_pushstring(L, tname);
  lua_rawset(L, LUA_REGISTRYINDEX);  /* registry[metatable] = name */
  return 1;
}


LUALIB_API void  luaL_getmetatable (lua_State *L, const char *tname) {
  lua_pushstring(L, tname);
  lua_rawget(L, LUA_REGISTRYINDEX);
}


LUALIB_API void *luaL_checkudata (lua_State *L, int ud, const char *tname) {
  const char *tn;
  if (!lua_getmetatable(L, ud)) return NULL;  /* no metatable? */
  lua_rawget(L, LUA_REGISTRYINDEX);  /* get registry[metatable] */
  tn = lua_tostring(L, -1);
  if (tn && (strcmp(tn, tname) == 0)) {
    lua_pop(L, 1);
    return lua_touserdata(L, ud);
  }
  else {
    lua_pop(L, 1);
    return NULL;
  }
}


LUALIB_API void luaL_checkstack (lua_State *L, int space, const char *mes) {
  if (!lua_checkstack(L, space))
    luaL_error(L, "stack overflow (%s)", mes);
}


LUALIB_API void luaL_checktype (lua_State *L, int narg, int t) {
  if (lua_type(L, narg) != t)
    tag_error(L, narg, t);
}


LUALIB_API void luaL_checkany (lua_State *L, int narg) {
  if (lua_type(L, narg) == LUA_TNONE)
    luaL_argerror(L, narg, "value expected");
}


LUALIB_API const char *luaL_checklstring (lua_State *L, int narg, size_t *len) {
  const char *s = lua_tostring(L, narg);
  if (!s) tag_error(L, narg, LUA_TSTRING);
  if (len) *len = lua_strlen(L, narg);
  return s;
}


LUALIB_API const char *luaL_optlstring (lua_State *L, int narg,
                                        const char *def, size_t *len) {
  if (lua_isnoneornil(L, narg)) {
    if (len)
      *len = (def ? strlen(def) : 0);
    return def;
  }
  else return luaL_checklstring(L, narg, len);
}


LUALIB_API lua_Number luaL_checknumber (lua_State *L, int narg) {
  lua_Number d = lua_tonumber(L, narg);
  if (d == 0 && !lua_isnumber(L, narg))  /* avoid extra test when d is not 0 */
    tag_error(L, narg, LUA_TNUMBER);
  return d;
}


LUALIB_API lua_Number luaL_optnumber (lua_State *L, int narg, lua_Number def) {
  if (lua_isnoneornil(L, narg)) return def;
  else return luaL_checknumber(L, narg);
}


LUALIB_API int luaL_getmetafield (lua_State *L, int obj, const char *event) {
  if (!lua_getmetatable(L, obj))  /* no metatable? */
    return 0;
  lua_pushstring(L, event);
  lua_rawget(L, -2);
  if (lua_isnil(L, -1)) {
    lua_pop(L, 2);  /* remove metatable and metafield */
    return 0;
  }
  else {
    lua_remove(L, -2);  /* remove only metatable */
    return 1;
  }
}


LUALIB_API int luaL_callmeta (lua_State *L, int obj, const char *event) {
  obj = abs_index(L, obj);
  if (!luaL_getmetafield(L, obj, event))  /* no metafield? */
    return 0;
  lua_pushvalue(L, obj);
  lua_call(L, 1, 1);
  return 1;
}


LUALIB_API void luaL_openlib (lua_State *L, const char *libname,
                              const luaL_reg *l, int nup) {
  if (libname) {
    lua_pushstring(L, libname);
    lua_gettable(L, LUA_GLOBALSINDEX);  /* check whether lib already exists */
    if (lua_isnil(L, -1)) {  /* no? */
      lua_pop(L, 1);
      lua_newtable(L);  /* create it */
      lua_pushstring(L, libname);
      lua_pushvalue(L, -2);
      lua_settable(L, LUA_GLOBALSINDEX);  /* register it with given name */
    }
    lua_insert(L, -(nup+1));  /* move library table to below upvalues */
  }
  for (; l->name; l++) {
    int i;
    lua_pushstring(L, l->name);
    for (i=0; i<nup; i++)  /* copy upvalues to the top */
      lua_pushvalue(L, -(nup+1));
    lua_pushcclosure(L, l->func, nup);
    lua_settable(L, -(nup+3));
  }
  lua_pop(L, nup);  /* remove upvalues */
}



/*
** {======================================================
** getn-setn: size for arrays
** =======================================================
*/

static int checkint (lua_State *L, int topop) {
  int n = (int)lua_tonumber(L, -1);
  if (n == 0 && !lua_isnumber(L, -1)) n = -1;
  lua_pop(L, topop);
  return n;
}


static void getsizes (lua_State *L) {
  lua_rawgeti(L, LUA_REGISTRYINDEX, ARRAYSIZE_REF);
  if (lua_isnil(L, -1)) {  /* no `size' table? */
    lua_pop(L, 1);  /* remove nil */
    lua_newtable(L);  /* create it */
    lua_pushvalue(L, -1);  /* `size' will be its own metatable */
    lua_setmetatable(L, -2);
    lua_pushliteral(L, "__mode");
    lua_pushliteral(L, "k");
    lua_rawset(L, -3);  /* metatable(N).__mode = "k" */
    lua_pushvalue(L, -1);
    lua_rawseti(L, LUA_REGISTRYINDEX, ARRAYSIZE_REF);  /* store in register */
  }
}


void luaL_setn (lua_State *L, int t, int n) {
  t = abs_index(L, t);
  lua_pushliteral(L, "n");
  lua_rawget(L, t);
  if (checkint(L, 1) >= 0) {  /* is there a numeric field `n'? */
    lua_pushliteral(L, "n");  /* use it */
    lua_pushnumber(L, (lua_Number)n);
    lua_rawset(L, t);
  }
  else {  /* use `sizes' */
    getsizes(L);
    lua_pushvalue(L, t);
    lua_pushnumber(L, (lua_Number)n);
    lua_rawset(L, -3);  /* sizes[t] = n */
    lua_pop(L, 1);  /* remove `sizes' */
  }
}


int luaL_getn (lua_State *L, int t) {
  int n;
  t = abs_index(L, t);
  lua_pushliteral(L, "n");  /* try t.n */
  lua_rawget(L, t);
  if ((n = checkint(L, 1)) >= 0) return n;
  getsizes(L);  /* else try sizes[t] */
  lua_pushvalue(L, t);
  lua_rawget(L, -2);
  if ((n = checkint(L, 2)) >= 0) return n;
  for (n = 1; ; n++) {  /* else must count elements */
    lua_rawgeti(L, t, n);
    if (lua_isnil(L, -1)) break;
    lua_pop(L, 1);
  }
  lua_pop(L, 1);
  return n - 1;
}

/* }====================================================== */



/*
** {======================================================
** Generic Buffer manipulation
** =======================================================
*/


#define bufflen(B)	((B)->p - (B)->buffer)
#define bufffree(B)	((size_t)(LUAL_BUFFERSIZE - bufflen(B)))

#define LIMIT	(LUA_MINSTACK/2)


static int emptybuffer (luaL_Buffer *B) {
  size_t l = bufflen(B);
  if (l == 0) return 0;  /* put nothing on stack */
  else {
    lua_pushlstring(B->L, B->buffer, l);
    B->p = B->buffer;
    B->lvl++;
    return 1;
  }
}


static void adjuststack (luaL_Buffer *B) {
  if (B->lvl > 1) {
    lua_State *L = B->L;
    int toget = 1;  /* number of levels to concat */
    size_t toplen = lua_strlen(L, -1);
    do {
      size_t l = lua_strlen(L, -(toget+1));
      if (B->lvl - toget + 1 >= LIMIT || toplen > l) {
        toplen += l;
        toget++;
      }
      else break;
    } while (toget < B->lvl);
    lua_concat(L, toget);
    B->lvl = B->lvl - toget + 1;
  }
}


LUALIB_API char *luaL_prepbuffer (luaL_Buffer *B) {
  if (emptybuffer(B))
    adjuststack(B);
  return B->buffer;
}


LUALIB_API void luaL_addlstring (luaL_Buffer *B, const char *s, size_t l) {
  while (l--)
    luaL_putchar(B, *s++);
}


LUALIB_API void luaL_addstring (luaL_Buffer *B, const char *s) {
  luaL_addlstring(B, s, strlen(s));
}


LUALIB_API void luaL_pushresult (luaL_Buffer *B) {
  emptybuffer(B);
  lua_concat(B->L, B->lvl);
  B->lvl = 1;
}


LUALIB_API void luaL_addvalue (luaL_Buffer *B) {
  lua_State *L = B->L;
  size_t vl = lua_strlen(L, -1);
  if (vl <= bufffree(B)) {  /* fit into buffer? */
    memcpy(B->p, lua_tostring(L, -1), vl);  /* put it there */
    B->p += vl;
    lua_pop(L, 1);  /* remove from stack */
  }
  else {
    if (emptybuffer(B))
      lua_insert(L, -2);  /* put buffer before new value */
    B->lvl++;  /* add new value into B stack */
    adjuststack(B);
  }
}


LUALIB_API void luaL_buffinit (lua_State *L, luaL_Buffer *B) {
  B->L = L;
  B->p = B->buffer;
  B->lvl = 0;
}

/* }====================================================== */


LUALIB_API int luaL_ref (lua_State *L, int t) {
  int ref;
  t = abs_index(L, t);
  if (lua_isnil(L, -1)) {
    lua_pop(L, 1);  /* remove from stack */
    return LUA_REFNIL;  /* `nil' has a unique fixed reference */
  }
  lua_rawgeti(L, t, FREELIST_REF);  /* get first free element */
  ref = (int)lua_tonumber(L, -1);  /* ref = t[FREELIST_REF] */
  lua_pop(L, 1);  /* remove it from stack */
  if (ref != 0) {  /* any free element? */
    lua_rawgeti(L, t, ref);  /* remove it from list */
    lua_rawseti(L, t, FREELIST_REF);  /* (t[FREELIST_REF] = t[ref]) */
  }
  else {  /* no free elements */
    ref = luaL_getn(L, t);
    if (ref < RESERVED_REFS)
      ref = RESERVED_REFS;  /* skip reserved references */
    ref++;  /* create new reference */
    luaL_setn(L, t, ref);
  }
  lua_rawseti(L, t, ref);
  return ref;
}


LUALIB_API void luaL_unref (lua_State *L, int t, int ref) {
  if (ref >= 0) {
    t = abs_index(L, t);
    lua_rawgeti(L, t, FREELIST_REF);
    lua_rawseti(L, t, ref);  /* t[ref] = t[FREELIST_REF] */
    lua_pushnumber(L, (lua_Number)ref);
    lua_rawseti(L, t, FREELIST_REF);  /* t[FREELIST_REF] = ref */
  }
}



/*
** {======================================================
** Load functions
** =======================================================
*/

typedef struct LoadF {
  FILE *f;
  char buff[LUAL_BUFFERSIZE];
} LoadF;


static const char *getF (lua_State *L, void *ud, size_t *size) {
  LoadF *lf = (LoadF *)ud;
  (void)L;
  if (feof(lf->f)) return NULL;
  *size = fread(lf->buff, 1, LUAL_BUFFERSIZE, lf->f);
  return (*size > 0) ? lf->buff : NULL;
}


static int errfile (lua_State *L, int fnameindex) {
  const char *filename = lua_tostring(L, fnameindex) + 1;
  lua_pushfstring(L, "cannot read %s: %s", filename, strerror(errno));
  lua_remove(L, fnameindex);
  return LUA_ERRFILE;
}


LUALIB_API int luaL_loadfile (lua_State *L, const char *filename) {
  LoadF lf;
  int status, readstatus;
  int c;
  int fnameindex = lua_gettop(L) + 1;  /* index of filename on the stack */
  if (filename == NULL) {
    lua_pushliteral(L, "=stdin");
    lf.f = stdin;
  }
  else {
    lua_pushfstring(L, "@%s", filename);
    lf.f = fopen(filename, "r");
  }
  if (lf.f == NULL) return errfile(L, fnameindex);  /* unable to open file */
  c = ungetc(getc(lf.f), lf.f);
  if (!(isspace(c) || isprint(c)) && lf.f != stdin) {  /* binary file? */
    fclose(lf.f);
    lf.f = fopen(filename, "rb");  /* reopen in binary mode */
    if (lf.f == NULL) return errfile(L, fnameindex); /* unable to reopen file */
  }
  status = lua_load(L, getF, &lf, lua_tostring(L, -1));
  readstatus = ferror(lf.f);
  if (lf.f != stdin) fclose(lf.f);  /* close file (even in case of errors) */
  if (readstatus) {
    lua_settop(L, fnameindex);  /* ignore results from `lua_load' */
    return errfile(L, fnameindex);
  }
  lua_remove(L, fnameindex);
  return status;
}


typedef struct LoadS {
  const char *s;
  size_t size;
} LoadS;


static const char *getS (lua_State *L, void *ud, size_t *size) {
  LoadS *ls = (LoadS *)ud;
  (void)L;
  if (ls->size == 0) return NULL;
  *size = ls->size;
  ls->size = 0;
  return ls->s;
}


LUALIB_API int luaL_loadbuffer (lua_State *L, const char *buff, size_t size,
                                const char *name) {
  LoadS ls;
  ls.s = buff;
  ls.size = size;
  return lua_load(L, getS, &ls, name);
}

/* }====================================================== */


/*
** {======================================================
** compatibility code
** =======================================================
*/


static void callalert (lua_State *L, int status) {
  if (status != 0) {
    lua_getglobal(L, "_ALERT");
    if (lua_isfunction(L, -1)) {
      lua_insert(L, -2);
      lua_call(L, 1, 0);
    }
    else {  /* no _ALERT function; print it on stderr */
      fprintf(stderr, "%s\n", lua_tostring(L, -2));
      lua_pop(L, 2);  /* remove error message and _ALERT */
    }
  }
}


static int aux_do (lua_State *L, int status) {
  if (status == 0) {  /* parse OK? */
    status = lua_pcall(L, 0, LUA_MULTRET, 0);  /* call main */
  }
  callalert(L, status);
  return status;
}


LUALIB_API int lua_dofile (lua_State *L, const char *filename) {
  return aux_do(L, luaL_loadfile(L, filename));
}


LUALIB_API int lua_dobuffer (lua_State *L, const char *buff, size_t size,
                          const char *name) {
  return aux_do(L, luaL_loadbuffer(L, buff, size, name));
}


LUALIB_API int lua_dostring (lua_State *L, const char *str) {
  return lua_dobuffer(L, str, strlen(str), str);
}

/* }====================================================== */
