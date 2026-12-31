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
 * Symbol   : `sub_5C4238`
 * Address  : 0x005C4238
 * Extent   : 0x005C4238 .. 0x005C42D0 (152 bytes, 38 instructions)
 * Symbol   : `sub_5C42D0`
 * Address  : 0x005C42D0
 * Extent   : 0x005C42D0 .. 0x005C42E0 (16 bytes, 4 instructions)
 * Symbol   : `sub_5C42E0`
 * Address  : 0x005C42E0
 * Extent   : 0x005C42E0 .. 0x005C42F0 (16 bytes, 4 instructions)
 * TOC      : 0x008AFE5C (disc)
 * Slots    : 0x008A8474, 0x008A8478, 0x008A847C, 0x008A849C,
 *            0x008A84A0 (disc)
 * Global   : `g_00856110`, at 0x00856110 (disc)
 * Global   : `g_00856130`, at 0x00856130 (disc)
 * Global   : `g_00856150`, at 0x00856150 (disc)
 * Global   : `g_1013F998`, at 0x1013F998 (disc)
 * BSS      : `g_10690B00`, at 0x10690B00 (disc), 580 bytes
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
 * of the European disc, 184 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_5C4238`.  Static initialization and destruction for `g_10690B00` (trailing alignment nop at 0x005C404C).
 * * `sub_5C42D0`.  Calls `sub_5C4238(0, 0xffff)`.
 * * `sub_5C42E0`.  Calls `sub_5C4238(1, 0xffff)`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (1 of its 3 functions differs).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The extent.  The last 4 bytes of `sub_5C4238` are a `nop` the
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

extern "C" {
extern char g_00856110[], g_00856130[], g_00856150[], g_1013F998[];

struct BaseA {
    void *vtbl;
    ~BaseA() { vtbl = g_00856110; }
};

struct DerivedA : BaseA {
    ~DerivedA() { vtbl = g_00856130; }
};

struct BaseB {
    void *vtbl;
    ~BaseB() { vtbl = g_00856150; }
};

struct DerivedB : BaseB {
    ~DerivedB() { vtbl = g_1013F998; }
};

struct Object {
    char pad[0x234];
    DerivedA first;
    DerivedB second;
    unsigned short a, b;
    unsigned char c;
    ~Object() {}
};

Object g_10690B00;

void sub_5C4238(int init, int priority)
{
    if (init == 1 && priority == 0xffff) {
        g_10690B00.a = 0;
        g_10690B00.b = 0;
        g_10690B00.first.vtbl = g_00856130;
        g_10690B00.c = 0;
        g_10690B00.second.vtbl = g_1013F998;
    }
    if (init == 0 && priority == 0xffff) {
        g_10690B00.~Object();
    }
}

void sub_5C42D0()
{
    sub_5C4238(0, (unsigned short)-1);
}

void sub_5C42E0()
{
    sub_5C4238(1, (unsigned short)-1);
}
}
