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
 * Symbol   : `sub_2D6938`
 * Address  : 0x002D6938
 * Extent   : 0x002D6938 .. 0x002D6A48 (272 bytes, 68 instructions)
 * Callee   : `sub_252958`, at 0x00252958 (disc)
 * Callee   : `sub_250E68`, at 0x00250E68 (disc)
 * Callee   : `sub_250E18`, at 0x00250E18 (disc)
 * Callee   : `sub_24F2F8`, at 0x0024F2F8 (disc)
 * Callee   : `sub_51F9E0`, at 0x0051F9E0 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x0089F2D8 (disc)
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 272 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_2D6938`.  When the object names a path, it advances a float on it and copies a point.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 1 function differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (1 of its 1 function differs).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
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

#include "mover.h"

struct sub_2D6938_owner {
    char pad_0[0x30];
    Vec f_30;
};

struct sub_2D6938_s0 {
    char pad_0[0x14];
    struct sub_2D6938_owner *f_14;
    char pad_18[0x24];
    int f_3c;
    char pad_40[0x70];
    float f_b0;
    float f_b4;
    float f_b8;
};

extern "C" {
extern float sub_252958(unsigned int, int);
extern float sub_250E68(float, float, float *, float, float, float, float);
extern float sub_250E18(unsigned int, float, float, int, int);
extern Vec sub_24F2F8(unsigned int, float, bool, Vec *);
extern void sub_51F9E0(unsigned int);
}

extern "C" void sub_2D6938(struct sub_2D6938_s0 *p0)
{
    Path *e = path_at(p0->f_3c);
    if (e) {
        Vec v;
        float r0 = sub_252958((unsigned int)e, 1);
        float r1 = sub_250E68(0.0f, r0, &p0->f_b0, p0->f_b4 * 0.5f, p0->f_b4 * 0.5f,
                              p0->f_b4, g_10731D00.step);
        p0->f_b8 = sub_250E18((unsigned int)e, p0->f_b8, r1, 1, 0);
        p0->f_14->f_30 = sub_24F2F8((unsigned int)e, p0->f_b8, 1, &v);
    }
    sub_51F9E0((unsigned int)p0->f_14);
}
