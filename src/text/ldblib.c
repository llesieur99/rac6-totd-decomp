/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * ldblib.c of Lua 5.0.2, the script engine of the game: the debug library.
 * Its 12 functions, with their names, are those of the public source; what
 * differs from it is in docs/LUA.md.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `luaopen_debug`
 * Address  : 0x00810650
 * Extent   : 0x00810650 .. 0x008106C8 (120 bytes, 30 instructions)
 * Symbol   : `debug`
 * Address  : 0x008106C8
 * Extent   : 0x008106C8 .. 0x008107A0 (216 bytes, 54 instructions)
 * Symbol   : `auxupvalue`
 * Address  : 0x008107A0
 * Extent   : 0x008107A0 .. 0x008108D0 (304 bytes, 76 instructions)
 * Symbol   : `setupvalue`
 * Address  : 0x008108D0
 * Extent   : 0x008108D0 .. 0x0081090C (60 bytes, 15 instructions)
 * Symbol   : `getupvalue`
 * Address  : 0x00810910
 * Extent   : 0x00810910 .. 0x00810918 (8 bytes, 2 instructions)
 * Symbol   : `setlocal`
 * Address  : 0x00810918
 * Extent   : 0x00810918 .. 0x00810A18 (256 bytes, 64 instructions)
 * Symbol   : `sethook`
 * Address  : 0x00810A18
 * Extent   : 0x00810A18 .. 0x00810BA8 (400 bytes, 100 instructions)
 * Symbol   : `hookf`
 * Address  : 0x00810BA8
 * Extent   : 0x00810BA8 .. 0x00810CD8 (304 bytes, 76 instructions)
 * Symbol   : `gethook`
 * Address  : 0x00810CD8
 * Extent   : 0x00810CD8 .. 0x00810E48 (368 bytes, 92 instructions)
 * Symbol   : `getlocal`
 * Address  : 0x00810E48
 * Extent   : 0x00810E48 .. 0x00810F68 (288 bytes, 72 instructions)
 * Symbol   : `errorfb`
 * Address  : 0x00810F68
 * Extent   : 0x00810F68 .. 0x00811260 (760 bytes, 190 instructions)
 * Symbol   : `getinfo`
 * Address  : 0x00811260
 * Extent   : 0x00811260 .. 0x00811738 (1240 bytes, 310 instructions)
 * Callee   : `fgets`, at 0x00814E00 (disc)
 * Callee   : `fwrite`, at 0x008159C0 (disc)
 * Callee   : `luaL_argerror`, at 0x0066CD70 (disc)
 * Callee   : `luaL_checkany`, at 0x0066CE78 (disc)
 * Callee   : `luaL_checklstring`, at 0x0066D728 (disc)
 * Callee   : `luaL_checknumber`, at 0x0066CF68 (disc)
 * Callee   : `luaL_checktype`, at 0x0066DAD0 (disc)
 * Callee   : `luaL_openlib`, at 0x0066BE88 (disc)
 * Callee   : `luaL_optlstring`, at 0x0066DCB0 (disc)
 * Callee   : `luaL_optnumber`, at 0x0066DB98 (disc)
 * Callee   : `lua_call`, at 0x00669090 (disc)
 * Callee   : `lua_concat`, at 0x00668B00 (disc)
 * Callee   : `lua_dostring`, at 0x0066C520 (disc)
 * Callee   : `lua_gethook`, at 0x006700C8 (disc)
 * Callee   : `lua_gethookcount`, at 0x006700D8 (disc)
 * Callee   : `lua_gethookmask`, at 0x006700D0 (disc)
 * Callee   : `lua_getinfo`, at 0x006715B8 (disc)
 * Callee   : `lua_getlocal`, at 0x00671020 (disc)
 * Callee   : `lua_getstack`, at 0x006700E8 (disc)
 * Callee   : `lua_gettop`, at 0x00668680 (disc)
 * Callee   : `lua_getupvalue`, at 0x00669448 (disc)
 * Callee   : `lua_insert`, at 0x0066A308 (disc)
 * Callee   : `lua_iscfunction`, at 0x0066AA50 (disc)
 * Callee   : `lua_isnumber`, at 0x0066AE60 (disc)
 * Callee   : `lua_isstring`, at 0x0066B838 (disc)
 * Callee   : `lua_newtable`, at 0x006690D0 (disc)
 * Callee   : `lua_pushcclosure`, at 0x00668E50 (disc)
 * Callee   : `lua_pushfstring`, at 0x006691D8 (disc)
 * Callee   : `lua_pushlightuserdata`, at 0x006687A0 (disc)
 * Callee   : `lua_pushlstring`, at 0x00668BF8 (disc)
 * Callee   : `lua_pushnil`, at 0x00668730 (disc)
 * Callee   : `lua_pushnumber`, at 0x00668750 (disc)
 * Callee   : `lua_pushstring`, at 0x0066B738 (disc)
 * Callee   : `lua_pushvalue`, at 0x0066A160 (disc)
 * Callee   : `lua_rawget`, at 0x00669F58 (disc)
 * Callee   : `lua_rawset`, at 0x00669B08 (disc)
 * Callee   : `lua_sethook`, at 0x00670068 (disc)
 * Callee   : `lua_setlocal`, at 0x00670EA8 (disc)
 * Callee   : `lua_settable`, at 0x00669C20 (disc)
 * Callee   : `lua_settop`, at 0x00668698 (disc)
 * Callee   : `lua_setupvalue`, at 0x006692F0 (disc)
 * Callee   : `lua_tonumber`, at 0x0066B308 (disc)
 * Callee   : `lua_tostring`, at 0x0066B078 (disc)
 * Callee   : `lua_type`, at 0x0066AB40 (disc)
 * Callee   : `strchr`, at 0x0081E190 (disc)
 * Callee   : `strcmp`, at 0x0081E3B0 (disc)
 * Callee   : `text.auxupvalue`, at 0x008107A0 (disc)
 * Global   : `g_10143DC8`, at 0x10143DC8 (disc)
 * Global   : `g_10143E98`, at 0x10143E98 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008ACD98 (disc), the first of the file's 40 TOC entries
 * Data     : `.data.rel.ro.local`, at 0x008415C0 (disc), 100 bytes
 * Data     : `.opd`, at 0x00886F40 (disc), 96 bytes
 * Data     : `.rodata`, at 0x100486B4 (disc), 1 bytes
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O3 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 4,324 bytes of
 *            the 12 functions are reproduced at their addresses; the file's
 *            descriptors, TOC entries, tables and constants and strings are
 *            the disc's, byte for byte.
 *
 * The proof
 * ---------
 * The file is compiled once, whole, and linked with each function at its
 * address, the file's data at the disc's and each string where the disc's
 * words hold it (docs/GATES.md, "A whole file and its data"):
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv ldblib.c
 */

/*
** $Id: ldblib.c,v 1.80 2003/04/03 13:35:34 roberto Exp $
** Interface from Lua to its debug API
** See Copyright Notice in lua.h
*/


#include "lua/libc/stdio.h"
#include "lua/libc/stdlib.h"
#include "lua/libc/string.h"

#define ldblib_c

#include "lua/lua.h"

#include "lua/lauxlib.h"
#include "lua/lualib.h"



static void settabss (lua_State *L, const char *i, const char *v) {
  lua_pushstring(L, i);
  lua_pushstring(L, v);
  lua_rawset(L, -3);
}


static void settabsi (lua_State *L, const char *i, int v) {
  lua_pushstring(L, i);
  lua_pushnumber(L, (lua_Number)v);
  lua_rawset(L, -3);
}


static int getinfo (lua_State *L) {
  lua_Debug ar;
  const char *options = luaL_optstring(L, 2, "flnSu");
  if (lua_isnumber(L, 1)) {
    if (!lua_getstack(L, (int)(lua_tonumber(L, 1)), &ar)) {
      lua_pushnil(L);  /* level out of range */
      return 1;
    }
  }
  else if (lua_isfunction(L, 1)) {
    lua_pushfstring(L, ">%s", options);
    options = lua_tostring(L, -1);
    lua_pushvalue(L, 1);
  }
  else
    return luaL_argerror(L, 1, "function or level expected");
  if (!lua_getinfo(L, options, &ar))
    return luaL_argerror(L, 2, "invalid option");
  lua_newtable(L);
  for (; *options; options++) {
    switch (*options) {
      case 'S':
        settabss(L, "source", ar.source);
        settabss(L, "short_src", ar.short_src);
        settabsi(L, "linedefined", ar.linedefined);
        settabss(L, "what", ar.what);
        break;
      case 'l':
        settabsi(L, "currentline", ar.currentline);
        break;
      case 'u':
        settabsi(L, "nups", ar.nups);
        break;
      case 'n':
        settabss(L, "name", ar.name);
        settabss(L, "namewhat", ar.namewhat);
        break;
      case 'f':
        lua_pushliteral(L, "func");
        lua_pushvalue(L, -3);
        lua_rawset(L, -3);
        break;
    }
  }
  return 1;  /* return table */
}
    

static int getlocal (lua_State *L) {
  lua_Debug ar;
  const char *name;
  if (!lua_getstack(L, luaL_checkint(L, 1), &ar))  /* level out of range? */
    return luaL_argerror(L, 1, "level out of range");
  name = lua_getlocal(L, &ar, luaL_checkint(L, 2));
  if (name) {
    lua_pushstring(L, name);
    lua_pushvalue(L, -2);
    return 2;
  }
  else {
    lua_pushnil(L);
    return 1;
  }
}


static int setlocal (lua_State *L) {
  lua_Debug ar;
  if (!lua_getstack(L, luaL_checkint(L, 1), &ar))  /* level out of range? */
    return luaL_argerror(L, 1, "level out of range");
  luaL_checkany(L, 3);
  lua_pushstring(L, lua_setlocal(L, &ar, luaL_checkint(L, 2)));
  return 1;
}


static int auxupvalue (lua_State *L, int get) {
  const char *name;
  int n = luaL_checkint(L, 2);
  luaL_checktype(L, 1, LUA_TFUNCTION);
  if (lua_iscfunction(L, 1)) return 0;  /* cannot touch C upvalues from Lua */
  name = get ? lua_getupvalue(L, 1, n) : lua_setupvalue(L, 1, n);
  if (name == NULL) return 0;
  lua_pushstring(L, name);
  lua_insert(L, -(get+1));
  return get + 1;
}


static int getupvalue (lua_State *L) {
  return auxupvalue(L, 1);
}


static int setupvalue (lua_State *L) {
  luaL_checkany(L, 3);
  return auxupvalue(L, 0);
}



static const char KEY_HOOK = 'h';


static void hookf (lua_State *L, lua_Debug *ar) {
  static const char *const hooknames[] =
    {"call", "return", "line", "count", "tail return"};
  lua_pushlightuserdata(L, (void *)&KEY_HOOK);
  lua_rawget(L, LUA_REGISTRYINDEX);
  if (lua_isfunction(L, -1)) {
    lua_pushstring(L, hooknames[(int)ar->event]);
    if (ar->currentline >= 0)
      lua_pushnumber(L, (lua_Number)ar->currentline);
    else lua_pushnil(L);
    lua_assert(lua_getinfo(L, "lS", ar));
    lua_call(L, 2, 0);
  }
  else
    lua_pop(L, 1);  /* pop result from gettable */
}


static int makemask (const char *smask, int count) {
  int mask = 0;
  if (strchr(smask, 'c')) mask |= LUA_MASKCALL;
  if (strchr(smask, 'r')) mask |= LUA_MASKRET;
  if (strchr(smask, 'l')) mask |= LUA_MASKLINE;
  if (count > 0) mask |= LUA_MASKCOUNT;
  return mask;
}


static char *unmakemask (int mask, char *smask) {
  int i = 0;
  if (mask & LUA_MASKCALL) smask[i++] = 'c';
  if (mask & LUA_MASKRET) smask[i++] = 'r';
  if (mask & LUA_MASKLINE) smask[i++] = 'l';
  smask[i] = '\0';
  return smask;
}


static int sethook (lua_State *L) {
  if (lua_isnoneornil(L, 1)) {
    lua_settop(L, 1);
    lua_sethook(L, NULL, 0, 0);  /* turn off hooks */
  }
  else {
    const char *smask = luaL_checkstring(L, 2);
    int count = luaL_optint(L, 3, 0);
    luaL_checktype(L, 1, LUA_TFUNCTION);
    lua_sethook(L, hookf, makemask(smask, count), count);
  }
  lua_pushlightuserdata(L, (void *)&KEY_HOOK);
  lua_pushvalue(L, 1);
  lua_rawset(L, LUA_REGISTRYINDEX);  /* set new hook */
  return 0;
}


static int gethook (lua_State *L) {
  char buff[5];
  int mask = lua_gethookmask(L);
  lua_Hook hook = lua_gethook(L);
  if (hook != NULL && hook != hookf)  /* external hook? */
    lua_pushliteral(L, "external hook");
  else {
    lua_pushlightuserdata(L, (void *)&KEY_HOOK);
    lua_rawget(L, LUA_REGISTRYINDEX);   /* get hook */
  }
  lua_pushstring(L, unmakemask(mask, buff));
  lua_pushnumber(L, (lua_Number)lua_gethookcount(L));
  return 3;
}


static int debug (lua_State *L) {
  for (;;) {
    char buffer[250];
    fputs("lua_debug> ", stderr);
    if (fgets(buffer, sizeof(buffer), stdin) == 0 ||
        strcmp(buffer, "cont\n") == 0)
      return 0;
    lua_dostring(L, buffer);
    lua_settop(L, 0);  /* remove eventual returns */
  }
}


#define LEVELS1	12	/* size of the first part of the stack */
#define LEVELS2	10	/* size of the second part of the stack */

static int errorfb (lua_State *L) {
  int level = 1;  /* skip level 0 (it's this function) */
  int firstpart = 1;  /* still before eventual `...' */
  lua_Debug ar;
  if (lua_gettop(L) == 0)
    lua_pushliteral(L, "");
  else if (!lua_isstring(L, 1)) return 1;  /* no string message */
  else lua_pushliteral(L, "\n");
  lua_pushliteral(L, "stack traceback:");
  while (lua_getstack(L, level++, &ar)) {
    if (level > LEVELS1 && firstpart) {
      /* no more than `LEVELS2' more levels? */
      if (!lua_getstack(L, level+LEVELS2, &ar))
        level--;  /* keep going */
      else {
        lua_pushliteral(L, "\n\t...");  /* too many levels */
        while (lua_getstack(L, level+LEVELS2, &ar))  /* find last levels */
          level++;
      }
      firstpart = 0;
      continue;
    }
    lua_pushliteral(L, "\n\t");
    lua_getinfo(L, "Snl", &ar);
    lua_pushfstring(L, "%s:", ar.short_src);
    if (ar.currentline > 0)
      lua_pushfstring(L, "%d:", ar.currentline);
    switch (*ar.namewhat) {
      case 'g':  /* global */ 
      case 'l':  /* local */
      case 'f':  /* field */
      case 'm':  /* method */
        lua_pushfstring(L, " in function `%s'", ar.name);
        break;
      default: {
        if (*ar.what == 'm')  /* main? */
          lua_pushfstring(L, " in main chunk");
        else if (*ar.what == 'C' || *ar.what == 't')
          lua_pushliteral(L, " ?");  /* C function or tail call */
        else
          lua_pushfstring(L, " in function <%s:%d>",
                             ar.short_src, ar.linedefined);
      }
    }
    lua_concat(L, lua_gettop(L));
  }
  lua_concat(L, lua_gettop(L));
  return 1;
}


static const luaL_reg dblib[] = {
  {"getlocal", getlocal},
  {"getinfo", getinfo},
  {"gethook", gethook},
  {"getupvalue", getupvalue},
  {"sethook", sethook},
  {"setlocal", setlocal},
  {"setupvalue", setupvalue},
  {"debug", debug},
  {"traceback", errorfb},
  {NULL, NULL}
};


LUALIB_API int luaopen_debug (lua_State *L) {
  luaL_openlib(L, LUA_DBLIBNAME, dblib, 0);
  lua_pushliteral(L, "_TRACEBACK");
  lua_pushcfunction(L, errorfb);
  lua_settable(L, LUA_GLOBALSINDEX);
  return 1;
}

