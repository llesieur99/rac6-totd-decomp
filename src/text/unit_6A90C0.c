/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Functions of one source file: routines and the functions that call
 * them.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_6A90C0`
 * Address  : 0x006A90C0
 * Extent   : 0x006A90C0 .. 0x006A93C8 (776 bytes, 194 instructions)
 * Symbol   : `sub_6A93C8`
 * Address  : 0x006A93C8
 * Extent   : 0x006A93C8 .. 0x006A948C (196 bytes, 49 instructions)
 * Symbol   : `sub_6A9490`
 * Address  : 0x006A9490
 * Extent   : 0x006A9490 .. 0x006A953C (172 bytes, 43 instructions)
 * Symbol   : `sub_6A9540`
 * Address  : 0x006A9540
 * Extent   : 0x006A9540 .. 0x006A9588 (72 bytes, 18 instructions)
 * Callee   : `sub_668680`, at 0x00668680 (disc)
 * Callee   : `sub_668698`, at 0x00668698 (disc)
 * Callee   : `sub_668730`, at 0x00668730 (disc)
 * Callee   : `sub_668750`, at 0x00668750 (disc)
 * Callee   : `sub_6687A0`, at 0x006687A0 (disc)
 * Callee   : `sub_668A68`, at 0x00668A68 (disc)
 * Callee   : `sub_6698E0`, at 0x006698E0 (disc)
 * Callee   : `sub_669B08`, at 0x00669B08 (disc)
 * Callee   : `sub_669C20`, at 0x00669C20 (disc)
 * Callee   : `sub_669F58`, at 0x00669F58 (disc)
 * Callee   : `sub_66A160`, at 0x0066A160 (disc)
 * Callee   : `sub_66A308`, at 0x0066A308 (disc)
 * Callee   : `sub_66A408`, at 0x0066A408 (disc)
 * Callee   : `sub_66A940`, at 0x0066A940 (disc)
 * Callee   : `sub_66AB40`, at 0x0066AB40 (disc)
 * Callee   : `sub_66B228`, at 0x0066B228 (disc)
 * Callee   : `sub_66B738`, at 0x0066B738 (disc)
 * Callee   : `sub_66BC70`, at 0x0066BC70 (disc)
 * Callee   : `sub_6A84D0`, at 0x006A84D0 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008AA6A0 (disc)
 * Global   : `g_1002C2B0`, at 0x1002C2B0 (disc)
 * Global   : `g_1002C0B8`, at 0x1002C0B8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 1216 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_6A90C0` pushes nil or looks up or creates typed Lua userdata.
 * * `sub_6A93C8` pushes an indexed value and registers its ownership.
 * * `sub_6A9490` stores the userdata at a numeric key.
 * * `sub_6A9540` pushes the userdata and registers its ownership.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (4 of its 4 functions differ).
 * * The language.  The file is C. The bytes of most bodies do not tell
 *   the two languages apart.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The extent.  The last 4 bytes of `sub_6A90C0` are a `nop` the
 *   compiler writes after its last return, inside the function's
 *   section.
 * * The file.  It holds the functions that show they share it; the
 *   game's file held others too, whose calls to these do not show it.
 * * The names.  Each `sub_` name is an alias: it says the place on the
 *   US disc where the function lies.
 *
 * Reopening condition
 * -------------------
 * The source matches the European disc. The gate has to be run on the
 * US disc before the bodies are proven there.
 */
typedef struct lua_State lua_State;
extern const char g_1002C2B0[], g_1002C0B8[];
extern void sub_66BC70(lua_State *, const char *);
extern void sub_66B738(lua_State *, const char *);
extern void sub_669F58(lua_State *, int);
extern int sub_66AB40(lua_State *, int);
extern void sub_6687A0(lua_State *, void *);
extern void sub_668698(lua_State *, int);
extern void *sub_668A68(lua_State *, unsigned);
extern void sub_66A160(lua_State *, int);
extern void sub_66A308(lua_State *, int);
extern void sub_669B08(lua_State *, int);
extern int sub_6698E0(lua_State *, int);
extern void sub_66A408(lua_State *, int);
extern int sub_66A940(lua_State *, int);
extern int sub_66B228(lua_State *, int);
extern void sub_668730(lua_State *);
extern void sub_668750(lua_State *, float);
extern int sub_668680(lua_State *);
extern int sub_6A84D0(lua_State *, int);
extern void sub_669C20(lua_State *, int);

void sub_6A90C0(lua_State *L, void *value, const char *type)
{
    if (!value)
        sub_668730(L);
    else {
        sub_66BC70(L, type);
        sub_66B738(L, g_1002C2B0);
        sub_669F58(L, -2);
        if (sub_66AB40(L, -1) == 0) {
            sub_668698(L, -2);
            sub_66B738(L, g_1002C2B0);
            sub_669F58(L, -10000);
        }
        sub_6687A0(L, value);
        sub_669F58(L, -2);
        if (sub_66AB40(L, -1) == 0) {
            void **slot;
            sub_668698(L, -2);
            sub_6687A0(L, value);
            slot = sub_668A68(L, sizeof(void *));
            *slot = value;
            sub_66A160(L, -1);
            sub_66A308(L, -4);
            sub_669B08(L, -3);
            sub_668698(L, -2);
            sub_66A160(L, -2);
            sub_6698E0(L, -2);
        } else {
            sub_66A308(L, -2);
            sub_668698(L, -2);
            sub_66B738(L, g_1002C0B8);
            sub_669F58(L, -10000);
            sub_66A940(L, -2);
            sub_669F58(L, -2);
            if (sub_66AB40(L, -1) == 5) {
                sub_66B738(L, type);
                sub_669F58(L, -2);
                if (sub_66B228(L, -1) == 1) {
                    sub_668698(L, -4);
                    sub_66A408(L, -2);
                    return;
                }
            }
            sub_66A160(L, -5);
            sub_6698E0(L, -5);
            sub_668698(L, -4);
        }
        sub_66A408(L, -2);
    }
}

void sub_6A93C8(lua_State *L, int table, long long key, void *value, const char *type)
{
    sub_668750(L, (float)key);
    sub_6A90C0(L, value, type);
    sub_6A84D0(L, sub_668680(L));
    sub_669C20(L, table);
}

void sub_6A9490(lua_State *L, int table, long long key, void *value, const char *type)
{
    sub_668750(L, (float)key);
    sub_6A90C0(L, value, type);
    sub_669C20(L, table);
}

void sub_6A9540(lua_State *L, void *value, const char *type)
{
    sub_6A90C0(L, value, type);
    sub_6A84D0(L, sub_668680(L));
}
