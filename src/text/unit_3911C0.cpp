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
 * Symbol   : `sub_3911C0`
 * Address  : 0x003911C0
 * Extent   : 0x003911C0 .. 0x003912A8 (232 bytes, 58 instructions)
 * Symbol   : `sub_3913E0`
 * Address  : 0x003913E0
 * Extent   : 0x003913E0 .. 0x00391490 (176 bytes, 44 instructions)
 * Symbol   : `sub_391490`
 * Address  : 0x00391490
 * Extent   : 0x00391490 .. 0x003914D8 (72 bytes, 18 instructions)
 * Callee   : `sub_251CD8`, at 0x00251CD8 (disc)
 * Callee   : `sub_502958`, at 0x00502958 (disc)
 * Callee   : `sub_506040`, at 0x00506040 (disc)
 * Callee   : `sub_24F148`, at 0x0024F148 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor gives
 * Slot     : 0x008A2668 (disc), the TOC entry the file reads
 * Global   : `g_10690580`, at 0x10690580 (disc)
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
 * of the European disc, 480 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_3911C0`. Performs cleanup by mode and clears the flag at 8.
 * * `sub_3913E0`. Sets the flag on success, calls cleanup on failure and returns the flag.
 * * `sub_391490`. Clears the mode and passes zero as the third argument.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (2 of its 3 functions differ).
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
 * * The extent.  The last 4 bytes of `sub_3911C0` are a `nop` the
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
struct sub_3911C0_s0;
struct sub_3911C0_s1;
struct sub_3911C0_s2;
struct sub_3911C0_s0 {
    struct sub_3911C0_s1 *f_0;
};
struct sub_3911C0_s1 {
    char pad_0[0x8];
    unsigned int f_8;
    unsigned int f_c;
    unsigned char f_10;
};
struct sub_3911C0_s2 {
    char pad_0[0x4];
    unsigned int f_4;
    bool f_8;
    char pad_9[0x3];
    unsigned int f_c;
};

extern "C" {
extern struct sub_3911C0_s0 g_10690580[];
extern void sub_251CD8(void);
extern void sub_502958(int);
extern void sub_506040(void);
}

extern "C" void sub_3911C0(struct sub_3911C0_s2 *p0, int p1)
{
    if (p0->f_8 != 0) {
        sub_251CD8();
        switch (p0->f_c) {
        case 1:
            sub_506040();
            sub_502958(0x8000);
            break;
        case 2:
            if (p1 != 0) {
                if (p0->f_4 != -1) {
                    struct sub_3911C0_s1 *v0 = g_10690580->f_0;
                    if (v0->f_10 != 0) {
                        v0->f_c = p0->f_4;
                        v0->f_10 = 1;
                    } else {
                        v0->f_8 = p0->f_4;
                    }
                    p0->f_4 = -1;
                }
            }
            break;
        }
        p0->f_8 = 0;
    }
}

extern "C" bool sub_24F148(void *, void *, void *, void *, void *);

extern "C" bool sub_3913E0(sub_3911C0_s2 *p0, void *p1, void *p2,
                            void *p3, void *p4, void *p5)
{
    if (!p0->f_8) {
        if (sub_24F148(p1, p2, p3, p4, p5))
            p0->f_8 = true;
        else
            sub_3911C0(p0, 1);
    }
    return p0->f_8;
}

extern "C" bool sub_391490(sub_3911C0_s2 *p0, void *p1, void *p2,
                            void *p3, void *p4)
{
    p0->f_c = 0;
    return sub_3913E0(p0, p1, 0, p2, p3, p4);
}
