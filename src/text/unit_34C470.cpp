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
 * Symbol   : `sub_34C470`
 * Address  : 0x0034C470
 * Extent   : 0x0034C470 .. 0x0034C660 (496 bytes, 124 instructions)
 * Symbol   : `sub_34C7A8`
 * Address  : 0x0034C7A8
 * Extent   : 0x0034C7A8 .. 0x0034C808 (96 bytes, 24 instructions)
 * Callee   : `sub_24EC28`, at 0x0024EC28 (disc)
 * Callee   : `sub_24F4F8`, at 0x0024F4F8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor gives
 * Slots    : 0x008A14E0, 0x008A14F8, 0x008A14FC, 0x008A1500,
 *            0x008A150C, 0x008A1510 (disc), the slots of the TOC
 *            entries they read
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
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
 * of the European disc, 592 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_34C470` leaves state 0, stores the new state at 0xA0 and starts
 *   what states 0, 1 and 2 need.
 * * `sub_34C7A8` stores a random float in [0, 3) at 0xA8 and sets state 0.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 2 functions differs).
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
 * * The forms.  The inline helpers and their names, the helper's
 *   `value` parameter, the one-case `switch` on the old state (an `if`
 *   gives 528 bytes), the 16-byte alignment of the message and the copy
 *   constructor of the handle are the forms that give the retail bytes.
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

struct __attribute__((aligned(16))) sub_34C470_msg {
    unsigned int f_0;
    char pad_4[0x60];
    int f_64;
    char pad_68[0x16];
    unsigned char f_7e;
    char pad_7f[0x1];
};

struct sub_34C470_handle {
    sub_34C470_handle(const sub_34C470_handle &o) : f_0(o.f_0) {}
    unsigned int f_0;
};

struct sub_34C470_obj {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x18];
    float f_30;
    int f_34;
    int f_38;
    char pad_3c[0x28];
    sub_34C470_handle f_64;
    char pad_68[0x38];
    int f_a0;
    int f_a4;
    float f_a8;
    float f_ac;
};

extern "C" {
extern unsigned int g_106755B0;
void sub_24EC28(unsigned int, int);
void sub_24F4F8(unsigned int, int);
void sub_252E28(sub_34C470_msg *, int);
sub_34C470_handle sub_24F0E8(sub_34C470_msg *);
}

static inline float sub_34C470_random()
{
    unsigned int r = g_106755B0 * 0x343FD + 0x269EC3;
    g_106755B0 = r >> 1;
    return (float)(r >> 8) * 5.9604645e-08f;
}

static inline sub_34C470_handle sub_34C470_play(sub_34C470_obj *p0, int value)
{
    sub_34C470_msg msg;
    sub_252E28(&msg, 0x83);
    msg.f_7e = 1;
    msg.f_0 = p0->f_14;
    msg.f_64 = value;
    return sub_24F0E8(&msg);
}

extern "C" void sub_34C470(sub_34C470_obj *p0, int state)
{
    switch (p0->f_a0) {
    case 0:
        sub_24EC28(p0->f_14, 0);
        break;
    }
    p0->f_a0 = state;
    p0->f_a4 = 0;
    switch (state) {
    case 0:
        sub_24F4F8(p0->f_14, 0);
        break;
    case 1: {
        p0->f_64 = sub_34C470_play(p0, 1);
        float f = sub_34C470_random() * 4.0f + 1.0f;
        p0->f_34 = 0;
        p0->f_38 = 0;
        p0->f_ac = f;
        p0->f_30 = f;
        break;
    }
    case 2:
        p0->f_64 = sub_34C470_play(p0, 1);
        break;
    }
}

extern "C" void sub_34C7A8(sub_34C470_obj *p0)
{
    p0->f_a8 = sub_34C470_random() * 3.0f + 0.0f;
    sub_34C470(p0, 0);
}
