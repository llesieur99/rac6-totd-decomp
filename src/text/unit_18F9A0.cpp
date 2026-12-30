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
 * Symbol   : `sub_18F9A0`
 * Address  : 0x0018F9A0
 * Extent   : 0x0018F9A0 .. 0x0018FA90 (240 bytes, 60 instructions)
 * Symbol   : `sub_18FA90`
 * Address  : 0x0018FA90
 * Extent   : 0x0018FA90 .. 0x0018FAC4 (52 bytes, 13 instructions)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_BEB88`, at 0x000BEB88 (disc)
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
 * of the European disc, 292 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_18F9A0`. Calls `sub_103E0(field, 0)` on each of the fields at
 *   0x24, 0x644, 0x648, 0x60c (7), 0x628 (7) and 0x600 (3).
 * * `sub_18FA90`. Calls `sub_BEB88`, then the routine.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (2 of its 2 functions differ).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The extent.  The last 4 bytes of `sub_18F9A0` are a `nop` the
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

struct sub_18F9A0_obj {
    char pad_0[0x24];
    unsigned int f_24;
    char pad_28[0x5d8];
    unsigned int f_600[3];
    unsigned int f_60c[7];
    unsigned int f_628[7];
    unsigned int f_644;
    unsigned int f_648;
};

extern "C" {
void sub_103E0(void *, int);
void sub_BEB88(char *);
void sub_18F9A0(struct sub_18F9A0_obj *p0);
void sub_18FA90(struct sub_18F9A0_obj *p0);
}

extern "C" void sub_18F9A0(struct sub_18F9A0_obj *p0)
{
    int i;

    sub_103E0(&p0->f_24, 0);
    sub_103E0(&p0->f_644, 0);
    sub_103E0(&p0->f_648, 0);
    for (i = 0; i < 7; i++)
        sub_103E0(&p0->f_60c[i], 0);
    for (i = 0; i < 7; i++)
        sub_103E0(&p0->f_628[i], 0);
    for (i = 0; i < 3; i++)
        sub_103E0(&p0->f_600[i], 0);
}

extern "C" void sub_18FA90(struct sub_18F9A0_obj *p0)
{
    sub_BEB88((char *)p0);
    sub_18F9A0(p0);
}
