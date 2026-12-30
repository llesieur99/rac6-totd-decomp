/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Functions of one source file: a routine and the functions that call
 * it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_7BD144`
 * Address  : 0x007BD144
 * Extent   : 0x007BD144 .. 0x007BD188 (68 bytes, 17 instructions)
 * Symbol   : `sub_7BD188`
 * Address  : 0x007BD188
 * Extent   : 0x007BD188 .. 0x007BD198 (16 bytes, 4 instructions)
 * Symbol   : `sub_7BD198`
 * Address  : 0x007BD198
 * Extent   : 0x007BD198 .. 0x007BD1A8 (16 bytes, 4 instructions)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008AC40C (disc)
 * Global   : `g_108508F0`, at 0x108508F0 (disc)
 * Global   : `g_108508C8`, at 0x108508C8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-exceptions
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
 * of the European disc, 100 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_7BD144`.  With `initialize` 1 and `priority` 65535, clears two
 *   global objects.
 * * `sub_7BD188`, `sub_7BD198`.  Call it with `initialize` 1 and 0.
 *
 * What is still a hypothesis
 * --------------------------
 * * The language.  The file is C. The bytes of most bodies do not tell
 *   the two languages apart.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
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

struct State_7BCEC4 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    unsigned long long f_10;
    unsigned int f_18;
};

extern unsigned int g_108508F0;
extern struct State_7BCEC4 g_108508C8;

void sub_7BD144(int initialize, int priority)
{
    if (priority == 0xffff && initialize == 1) {
        g_108508F0 = 0;
        g_108508C8.f_0 = 0;
        g_108508C8.f_4 = 0;
        g_108508C8.f_8 = 0;
        g_108508C8.f_10 = 0;
        g_108508C8.f_18 = 0;
    }
}

void sub_7BD188(void)
{
    sub_7BD144(1, (unsigned short)-1);
}

void sub_7BD198(void)
{
    sub_7BD144(0, (unsigned short)-1);
}
