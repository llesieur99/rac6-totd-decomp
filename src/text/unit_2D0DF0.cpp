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
 * Symbol   : `sub_2D0DF0`
 * Address  : 0x002D0DF0
 * Extent   : 0x002D0DF0 .. 0x002D0E14 (36 bytes, 9 instructions)
 * Symbol   : `sub_2D0EB0`
 * Address  : 0x002D0EB0
 * Extent   : 0x002D0EB0 .. 0x002D0EF0 (64 bytes, 16 instructions)
 * Symbol   : `sub_2D0EF0`
 * Address  : 0x002D0EF0
 * Extent   : 0x002D0EF0 .. 0x002D0F14 (36 bytes, 9 instructions)
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x0089F16C (disc)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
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
 * of the European disc, 136 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_2D0DF0`.  Returns the entry at index p0 (stride 0x7c) starting at
 *   0x10af8 inside `g_101EFB20`.
 * * `sub_2D0EB0`.  Returns the sub-entry at index p1 (stride 0xc) inside
 *   `sub_2D0DF0(p0)`.
 * * `sub_2D0EF0`.  Returns the 32-bit field at 0x78 of `sub_2D0DF0(p0)`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (3 of its 3 functions differ).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The table.  The entries of `g_101EFB20` are 0x7C bytes. The arrays
 *   at 0x10148 and 0x10AF8 are 20 entries apart; whether they are one
 *   array or two is not known.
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

struct Entry_101EFB20 {
    char pad_0[0x78];
    unsigned int f_78;
};

struct Table_101EFB20 {
    char pad_0[0x10148];
    struct Entry_101EFB20 entries_10148[20];
    struct Entry_101EFB20 entries_10af8[1];
};

extern "C" {
extern struct Table_101EFB20 g_101EFB20;
struct Entry_101EFB20 *sub_2D0DF0(int p0);
char *sub_2D0EB0(int p0, int p1);
unsigned int sub_2D0EF0(int p0);
}

extern "C" struct Entry_101EFB20 *sub_2D0DF0(int p0)
{
    return &g_101EFB20.entries_10af8[p0];
}

extern "C" char *sub_2D0EB0(int p0, int p1)
{
    return (char *)sub_2D0DF0(p0) + p1 * 0xc;
}

extern "C" unsigned int sub_2D0EF0(int p0)
{
    return sub_2D0DF0(p0)->f_78;
}
