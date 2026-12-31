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
 * Symbol   : `sub_3A0268`
 * Address  : 0x003A0268
 * Extent   : 0x003A0268 .. 0x003A0450 (488 bytes, 122 instructions)
 * Symbol   : `sub_3A0518`
 * Address  : 0x003A0518
 * Extent   : 0x003A0518 .. 0x003A0520 (8 bytes, 2 instructions)
 * Symbol   : `sub_3A0520`
 * Address  : 0x003A0520
 * Extent   : 0x003A0520 .. 0x003A0558 (56 bytes, 14 instructions)
 * Callee   : `sub_494348`, at 0x00494348 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_2513F8`, at 0x002513F8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor gives
 * Slot     : 0x008A2E58 (disc), the first of the TOC entries the file
 *            reads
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
 * of the European disc, 552 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_3A0268`.  Update timers or send a message and record the state.
 * * `sub_3A0518`.  It calls `sub_3A0268(p0, 1)`.
 * * `sub_3A0520`.  It calls `sub_2513F8(p0)` and then `sub_3A0268(p0, 0)`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 3 functions differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (2 of its 3 functions differ).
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

struct sub_3A0268_sub {
    char pad_0[0x40];
    char *f_40;
    char pad_44[0x24];
    int f_68;
};

struct sub_3A0268_ent {
    char pad_0[0x54];
    struct sub_3A0268_sub *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};

struct sub_3A0268_obj {
    char pad_0[0x14];
    struct sub_3A0268_ent *f_14;
    char pad_18[0xCC];
    float f_e4;
    char pad_e8[0x8];
    int f_f0;
    int f_f4;
    float f_f8;
};

struct __attribute__((aligned(16))) sub_3A0268_msg {
    struct sub_3A0268_ent *f_0;
    char pad_4[0x60];
    int f_64;
    char pad_68[0x18];
};

struct sub_3A0268_handle {
    unsigned int value;
    ~sub_3A0268_handle() {}
};

extern "C" {
extern void sub_494348(struct sub_3A0268_ent *, char *, float, float, float);
extern void sub_252E28(struct sub_3A0268_msg *, int);
extern sub_3A0268_handle sub_24F0E8(struct sub_3A0268_msg *);
extern void sub_2513F8(struct sub_3A0268_obj *);
void sub_3A0268(struct sub_3A0268_obj *p0, int state);
void sub_3A0518(struct sub_3A0268_obj *p0);
void sub_3A0520(struct sub_3A0268_obj *p0);
}

extern "C" void sub_3A0268(struct sub_3A0268_obj *p0, int state)
{
    switch (state) {
    case 0:
        p0->f_f8 = 10.0f;
        break;
    case 1: {
        struct sub_3A0268_ent *ent = p0->f_14;
        struct sub_3A0268_sub *sub = ent->f_54;
        char *p = sub->f_40 + 0x20;
        sub_494348(ent, p, 0.0f, 1.0f, 0.05f);
        struct sub_3A0268_ent *ent2 = p0->f_14;
        const unsigned long long mask = ((1ULL << ent2->f_54->f_68) - 1ULL) << 1;
        ent2->f_118 = mask | ent2->f_118;
        struct sub_3A0268_msg buf;
        sub_252E28(&buf, 3);
        buf.f_0 = p0->f_14;
        buf.f_64 = 1;
        sub_24F0E8(&buf);
        break;
    }
    case 2:
        p0->f_f8 = p0->f_e4;
        p0->f_f4 = 0;
        break;
    case 3: {
        struct sub_3A0268_ent *ent = p0->f_14;
        sub_494348(ent, ent->f_54->f_40, 0.0f, 1.0f, 0.05f);
        struct sub_3A0268_msg buf;
        sub_252E28(&buf, 0x25);
        buf.f_0 = p0->f_14;
        buf.f_64 = 1;
        sub_24F0E8(&buf);
        break;
    }
    }
    p0->f_f0 = state;
}

extern "C" void sub_3A0518(struct sub_3A0268_obj *p0)
{
    sub_3A0268(p0, 1);
}

extern "C" void sub_3A0520(struct sub_3A0268_obj *p0)
{
    sub_2513F8(p0);
    sub_3A0268(p0, 0);
}
