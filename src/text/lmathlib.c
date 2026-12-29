/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * lmathlib.c of Lua 5.0.2, the script engine of the game: the mathematics
 * library.  Its 25 functions, with their names, are those of the public
 * source; what differs from it is in docs/LUA.md.  The functions are the
 * single-precision ones and pi is a float constant, as the disc's calls
 * show; the rounding inside math.random stays the double one.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `luaopen_math`
 * Address  : 0x00677818
 * Extent   : 0x00677818 .. 0x006778C4 (172 bytes, 43 instructions)
 * Symbol   : `math_rad`
 * Address  : 0x006778C8
 * Extent   : 0x006778C8 .. 0x00677914 (76 bytes, 19 instructions)
 * Symbol   : `math_deg`
 * Address  : 0x00677918
 * Extent   : 0x00677918 .. 0x00677964 (76 bytes, 19 instructions)
 * Symbol   : `math_abs`
 * Address  : 0x00677968
 * Extent   : 0x00677968 .. 0x006779B0 (72 bytes, 18 instructions)
 * Symbol   : `math_randomseed`
 * Address  : 0x006779B0
 * Extent   : 0x006779B0 .. 0x006779F4 (68 bytes, 17 instructions)
 * Symbol   : `math_max`
 * Address  : 0x006779F8
 * Extent   : 0x006779F8 .. 0x00677AA8 (176 bytes, 44 instructions)
 * Symbol   : `math_min`
 * Address  : 0x00677AA8
 * Extent   : 0x00677AA8 .. 0x00677B58 (176 bytes, 44 instructions)
 * Symbol   : `math_random`
 * Address  : 0x00677B58
 * Extent   : 0x00677B58 .. 0x00677E98 (832 bytes, 208 instructions)
 * Symbol   : `math_exp`
 * Address  : 0x00677E98
 * Extent   : 0x00677E98 .. 0x00677EE4 (76 bytes, 19 instructions)
 * Symbol   : `math_log10`
 * Address  : 0x00677EE8
 * Extent   : 0x00677EE8 .. 0x00677F3C (84 bytes, 21 instructions)
 * Symbol   : `math_log`
 * Address  : 0x00677F40
 * Extent   : 0x00677F40 .. 0x00677F94 (84 bytes, 21 instructions)
 * Symbol   : `math_sqrt`
 * Address  : 0x00677F98
 * Extent   : 0x00677F98 .. 0x00677FF8 (96 bytes, 24 instructions)
 * Symbol   : `math_ldexp`
 * Address  : 0x00677FF8
 * Extent   : 0x00677FF8 .. 0x00678080 (136 bytes, 34 instructions)
 * Symbol   : `math_frexp`
 * Address  : 0x00678080
 * Extent   : 0x00678080 .. 0x0067811C (156 bytes, 39 instructions)
 * Symbol   : `math_mod`
 * Address  : 0x00678120
 * Extent   : 0x00678120 .. 0x00678194 (116 bytes, 29 instructions)
 * Symbol   : `math_floor`
 * Address  : 0x00678198
 * Extent   : 0x00678198 .. 0x006781E4 (76 bytes, 19 instructions)
 * Symbol   : `math_ceil`
 * Address  : 0x006781E8
 * Extent   : 0x006781E8 .. 0x00678234 (76 bytes, 19 instructions)
 * Symbol   : `math_atan2`
 * Address  : 0x00678238
 * Extent   : 0x00678238 .. 0x006782AC (116 bytes, 29 instructions)
 * Symbol   : `math_atan`
 * Address  : 0x006782B0
 * Extent   : 0x006782B0 .. 0x006782FC (76 bytes, 19 instructions)
 * Symbol   : `math_acos`
 * Address  : 0x00678300
 * Extent   : 0x00678300 .. 0x0067834C (76 bytes, 19 instructions)
 * Symbol   : `math_asin`
 * Address  : 0x00678350
 * Extent   : 0x00678350 .. 0x0067839C (76 bytes, 19 instructions)
 * Symbol   : `math_tan`
 * Address  : 0x006783A0
 * Extent   : 0x006783A0 .. 0x006783EC (76 bytes, 19 instructions)
 * Symbol   : `math_cos`
 * Address  : 0x006783F0
 * Extent   : 0x006783F0 .. 0x00678444 (84 bytes, 21 instructions)
 * Symbol   : `math_sin`
 * Address  : 0x00678448
 * Extent   : 0x00678448 .. 0x0067849C (84 bytes, 21 instructions)
 * Symbol   : `math_pow`
 * Address  : 0x006784A0
 * Extent   : 0x006784A0 .. 0x00678514 (116 bytes, 29 instructions)
 * Callee   : `acosf`, at 0x006CA678 (disc)
 * Callee   : `asinf`, at 0x006CA7C0 (disc)
 * Callee   : `atan2`, at 0x006CA900 (disc)
 * Callee   : `atanf`, at 0x006CAA88 (disc)
 * Callee   : `ceilf`, at 0x006CABE8 (disc)
 * Callee   : `expf`, at 0x006CAC70 (disc)
 * Callee   : `floor`, at 0x006CADD8 (disc)
 * Callee   : `floorf`, at 0x006CADD8 (disc)
 * Callee   : `fmod`, at 0x006CAE60 (disc)
 * Callee   : `frexp`, at 0x006CB290 (disc)
 * Callee   : `ldexp`, at 0x006CB2E0 (disc)
 * Callee   : `luaL_argerror`, at 0x0066CD70 (disc)
 * Callee   : `luaL_checknumber`, at 0x0066CF68 (disc)
 * Callee   : `luaL_error`, at 0x0066CBF8 (disc)
 * Callee   : `luaL_openlib`, at 0x0066BE88 (disc)
 * Callee   : `lua_gettop`, at 0x00668680 (disc)
 * Callee   : `lua_pushcclosure`, at 0x00668E50 (disc)
 * Callee   : `lua_pushlstring`, at 0x00668BF8 (disc)
 * Callee   : `lua_pushnumber`, at 0x00668750 (disc)
 * Callee   : `lua_settable`, at 0x00669C20 (disc)
 * Callee   : `pow`, at 0x006CB380 (disc)
 * Callee   : `rand`, at 0x0081D548 (disc)
 * Callee   : `sqrtf`, at 0x006CC060 (disc)
 * Callee   : `srand`, at 0x0081DFA8 (disc)
 * Callee   : `sub_6CCE98`, at 0x006CCE98 (disc)
 * Callee   : `sub_6CD0C8`, at 0x006CD0C8 (disc)
 * Callee   : `tanf`, at 0x006CC1A8 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008AA088 (disc), the first of the file's 10 TOC entries
 * Data     : `.data.rel.ro.local`, at 0x00840E48 (disc), 200 bytes
 * Data     : `.opd`, at 0x0087E108 (disc), 200 bytes
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O3 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 3,252 bytes of
 *            the 25 functions are reproduced at their addresses; the file's
 *            descriptors, TOC entries, tables and constants and strings are
 *            the disc's, byte for byte.
 *
 * The proof
 * ---------
 * The file is compiled once, whole, and linked with each function at its
 * address, the file's data at the disc's and each string where the disc's
 * words hold it (docs/GATES.md, "A whole file and its data"):
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv lmathlib.c
 */

/*
** $Id: lmathlib.c,v 1.56 2003/03/11 12:30:37 roberto Exp $
** Standard mathematical library
** See Copyright Notice in lua.h
*/


#include "lua/libc/stdlib.h"
#include "lua/libc/math.h"

#define lmathlib_c

#include "lua/lua.h"

#include "lua/lauxlib.h"
#include "lua/lualib.h"


#undef PI
#define PI (3.14159265358979323846f)
#define RADIANS_PER_DEGREE (PI/180.0f)



/*
** If you want Lua to operate in degrees (instead of radians),
** define USE_DEGREES
*/
#ifdef USE_DEGREES
#define FROMRAD(a)	((a)/RADIANS_PER_DEGREE)
#define TORAD(a)	((a)*RADIANS_PER_DEGREE)
#else
#define FROMRAD(a)	(a)
#define TORAD(a)	(a)
#endif


static int math_abs (lua_State *L) {
  lua_pushnumber(L, fabs(luaL_checknumber(L, 1)));
  return 1;
}

static int math_sin (lua_State *L) {
  lua_pushnumber(L, sin(TORAD(luaL_checknumber(L, 1))));
  return 1;
}

static int math_cos (lua_State *L) {
  lua_pushnumber(L, cos(TORAD(luaL_checknumber(L, 1))));
  return 1;
}

static int math_tan (lua_State *L) {
  lua_pushnumber(L, tanf(TORAD(luaL_checknumber(L, 1))));
  return 1;
}

static int math_asin (lua_State *L) {
  lua_pushnumber(L, FROMRAD(asinf(luaL_checknumber(L, 1))));
  return 1;
}

static int math_acos (lua_State *L) {
  lua_pushnumber(L, FROMRAD(acosf(luaL_checknumber(L, 1))));
  return 1;
}

static int math_atan (lua_State *L) {
  lua_pushnumber(L, FROMRAD(atanf(luaL_checknumber(L, 1))));
  return 1;
}

static int math_atan2 (lua_State *L) {
  lua_pushnumber(L, FROMRAD(atan2(luaL_checknumber(L, 1), luaL_checknumber(L, 2))));
  return 1;
}

static int math_ceil (lua_State *L) {
  lua_pushnumber(L, ceilf(luaL_checknumber(L, 1)));
  return 1;
}

static int math_floor (lua_State *L) {
  lua_pushnumber(L, floorf(luaL_checknumber(L, 1)));
  return 1;
}

static int math_mod (lua_State *L) {
  lua_pushnumber(L, fmod(luaL_checknumber(L, 1), luaL_checknumber(L, 2)));
  return 1;
}

static int math_sqrt (lua_State *L) {
  lua_pushnumber(L, sqrtf(luaL_checknumber(L, 1)));
  return 1;
}

static int math_pow (lua_State *L) {
  lua_pushnumber(L, pow(luaL_checknumber(L, 1), luaL_checknumber(L, 2)));
  return 1;
}

static int math_log (lua_State *L) {
  lua_pushnumber(L, log(luaL_checknumber(L, 1)));
  return 1;
}

static int math_log10 (lua_State *L) {
  lua_pushnumber(L, log10(luaL_checknumber(L, 1)));
  return 1;
}

static int math_exp (lua_State *L) {
  lua_pushnumber(L, expf(luaL_checknumber(L, 1)));
  return 1;
}

static int math_deg (lua_State *L) {
  lua_pushnumber(L, luaL_checknumber(L, 1)/RADIANS_PER_DEGREE);
  return 1;
}

static int math_rad (lua_State *L) {
  lua_pushnumber(L, luaL_checknumber(L, 1)*RADIANS_PER_DEGREE);
  return 1;
}

static int math_frexp (lua_State *L) {
  int e;
  lua_pushnumber(L, frexp(luaL_checknumber(L, 1), &e));
  lua_pushnumber(L, e);
  return 2;
}

static int math_ldexp (lua_State *L) {
  lua_pushnumber(L, ldexp(luaL_checknumber(L, 1), luaL_checkint(L, 2)));
  return 1;
}



static int math_min (lua_State *L) {
  int n = lua_gettop(L);  /* number of arguments */
  lua_Number dmin = luaL_checknumber(L, 1);
  int i;
  for (i=2; i<=n; i++) {
    lua_Number d = luaL_checknumber(L, i);
    if (d < dmin)
      dmin = d;
  }
  lua_pushnumber(L, dmin);
  return 1;
}


static int math_max (lua_State *L) {
  int n = lua_gettop(L);  /* number of arguments */
  lua_Number dmax = luaL_checknumber(L, 1);
  int i;
  for (i=2; i<=n; i++) {
    lua_Number d = luaL_checknumber(L, i);
    if (d > dmax)
      dmax = d;
  }
  lua_pushnumber(L, dmax);
  return 1;
}


static int math_random (lua_State *L) {
  /* the `%' avoids the (rare) case of r==1, and is needed also because on
     some systems (SunOS!) `rand()' may return a value larger than RAND_MAX */
  lua_Number r = (lua_Number)(rand()%RAND_MAX) / (lua_Number)RAND_MAX;
  switch (lua_gettop(L)) {  /* check number of arguments */
    case 0: {  /* no arguments */
      lua_pushnumber(L, r);  /* Number between 0 and 1 */
      break;
    }
    case 1: {  /* only upper limit */
      int u = luaL_checkint(L, 1);
      luaL_argcheck(L, 1<=u, 1, "interval is empty");
      lua_pushnumber(L, (int)floor(r*u)+1);  /* int between 1 and `u' */
      break;
    }
    case 2: {  /* lower and upper limits */
      int l = luaL_checkint(L, 1);
      int u = luaL_checkint(L, 2);
      luaL_argcheck(L, l<=u, 2, "interval is empty");
      lua_pushnumber(L, (int)floor(r*(u-l+1))+l);  /* int between `l' and `u' */
      break;
    }
    default: return luaL_error(L, "wrong number of arguments");
  }
  return 1;
}


static int math_randomseed (lua_State *L) {
  srand(luaL_checkint(L, 1));
  return 0;
}


static const luaL_reg mathlib[] = {
  {"abs",   math_abs},
  {"sin",   math_sin},
  {"cos",   math_cos},
  {"tan",   math_tan},
  {"asin",  math_asin},
  {"acos",  math_acos},
  {"atan",  math_atan},
  {"atan2", math_atan2},
  {"ceil",  math_ceil},
  {"floor", math_floor},
  {"mod",   math_mod},
  {"frexp", math_frexp},
  {"ldexp", math_ldexp},
  {"sqrt",  math_sqrt},
  {"min",   math_min},
  {"max",   math_max},
  {"log",   math_log},
  {"log10", math_log10},
  {"exp",   math_exp},
  {"deg",   math_deg},
  {"pow",   math_pow},
  {"rad",   math_rad},
  {"random",     math_random},
  {"randomseed", math_randomseed},
  {NULL, NULL}
};


/*
** Open math library
*/
LUALIB_API int luaopen_math (lua_State *L) {
  luaL_openlib(L, LUA_MATHLIBNAME, mathlib, 0);
  lua_pushliteral(L, "pi");
  lua_pushnumber(L, PI);
  lua_settable(L, -3);
  lua_pushliteral(L, "__pow");
  lua_pushcfunction(L, math_pow);
  lua_settable(L, LUA_GLOBALSINDEX);
  return 1;
}

