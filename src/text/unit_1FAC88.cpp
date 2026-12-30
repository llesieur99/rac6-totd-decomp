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
 * Symbol   : `sub_1FAC88`
 * Address  : 0x001FAC88
 * Extent   : 0x001FAC88 .. 0x001FAD98 (272 bytes, 68 instructions)
 * Symbol   : `sub_1FAD98`
 * Address  : 0x001FAD98
 * Extent   : 0x001FAD98 .. 0x001FAD9C (4 bytes, 1 instruction)
 * Callee   : `sub_13C40`, at 0x00013C40 (disc)
 * Callee   : `sub_10A40`, at 0x00010A40 (disc)
 * Callee   : `sub_10500`, at 0x00010500 (disc)
 * Callee   : `sub_13850`, at 0x00013850 (disc)
 * Callee   : `sub_10340`, at 0x00010340 (disc)
 * Callee   : `sub_10DB0`, at 0x00010DB0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00895BD8, 0x00895BEC (disc)
 * Global   : `g_106EE894`, at 0x106EE894 (disc)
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
 * of the European disc, 276 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_1FAC88`. Calls three routines, then walks the ring buffer at
 *   0x9124 of its object and calls three routines on each element.
 * * `sub_1FAD98`. Calls the routine.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (1 of its 2 functions differs).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The extent.  The last 4 bytes of `sub_1FAC88` are a `nop` the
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

struct sub_1FAC88_elem {
    char pad_0[0x10];
    float f_10;
    int f_14;
};

struct sub_1FAC88_ring {
    char *base;
    unsigned int stride;
    unsigned int capacity;
    unsigned int head;
    char pad_10[0x4];
    unsigned int count;
};

struct sub_1FAC88_bank {
    int f_0;
};

struct sub_1FAC88_obj {
    char pad_0[0x9124];
    struct sub_1FAC88_ring ring;
};

extern "C" {
void sub_13C40(void);
void sub_10A40(int);
void sub_10500(unsigned int);
char *sub_13850(struct sub_1FAC88_bank *, short);
void sub_10340(char *);
void sub_10DB0(struct sub_1FAC88_elem *, float, float, float);
extern struct sub_1FAC88_bank g_106EE894;
void sub_1FAC88(struct sub_1FAC88_obj *p0);
void sub_1FAD98(struct sub_1FAC88_obj *p0);
}

static inline struct sub_1FAC88_elem *sub_1FAC88_at(struct sub_1FAC88_ring *r,
                                                    unsigned int i)
{
    unsigned int k = r->head + i;
    if (k >= r->capacity)
        k -= r->capacity;
    return (struct sub_1FAC88_elem *)(r->base + k * r->stride);
}

extern "C" void sub_1FAC88(struct sub_1FAC88_obj *p0)
{
    sub_13C40();
    sub_10A40(5);
    sub_10500(0x7f7f7fff);
    struct sub_1FAC88_ring *r = &p0->ring;
    for (unsigned int i = 0; i < r->count; i++) {
        struct sub_1FAC88_elem *e = sub_1FAC88_at(r, i);
        sub_10340(sub_13850(&g_106EE894, e->f_14 + 66));
        sub_10DB0(e, e->f_10, 0.125f, 0.125f);
    }
}

extern "C" void sub_1FAD98(struct sub_1FAC88_obj *p0)
{
    sub_1FAC88(p0);
}
