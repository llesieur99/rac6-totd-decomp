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
 * Symbol   : `sub_79B1D0`
 * Address  : 0x0079B1D0
 * Extent   : 0x0079B1D0 .. 0x0079B2BC (236 bytes, 59 instructions)
 * Symbol   : `sub_79B2BC`
 * Address  : 0x0079B2BC
 * Extent   : 0x0079B2BC .. 0x0079B2CC (16 bytes, 4 instructions)
 * Symbol   : `sub_79B2CC`
 * Address  : 0x0079B2CC
 * Extent   : 0x0079B2CC .. 0x0079B2DC (16 bytes, 4 instructions)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008AC18C (disc)
 * Global   : `g_10850698`, at 0x10850698 (disc)
 * Global   : `g_10037B40`, at 0x10037B40 (disc)
 * Global   : `g_1003D580`, at 0x1003D580 (disc)
 * Callee   : `sub_62BAB0`, at 0x0062BAB0 (disc)
 * File TOC : 0x0085919C (disc)
 * File slots : 0x008591A0, 0x008591AC, 0x008591B0 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $)
 * Flags    : -O2 -falign-functions=4 -fno-exceptions
 *            -ffunction-sections -mminimal-toc
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 268 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_79B1D0` constructs or destroys the string object of its file.
 * * `sub_79B2BC` and `sub_79B2CC` run it to destroy and to construct.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-mminimal-toc` is the file's: without it the file fails
 *   (3 of its 3 functions differ).
 * * The compiler.  The functions lie in the range docs/COMPILER.md
 *   gives GCC 4.0.2, and the same file with GCC 4.1.1 does not
 *   reproduce them.
 * * The language.  The file is C, as the accepted initialisers above the
 *   C++ classes are.  The bytes do not tell the two languages apart.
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

struct sub_79B1D0_s0 {
    unsigned int allocator_0;
    union {
        char buf[16];
        char *ptr;
    } bx_4;
    unsigned int size_14;
    unsigned int res_18;
};

extern struct sub_79B1D0_s0 g_10850698;
extern const char g_10037B40[];
extern const char g_1003D580[];
extern void sub_62BAB0(void *, const char *, int, const char *);

static inline void tidy(struct sub_79B1D0_s0 *s, int built)
{
    if (built && s->res_18 >= 16)
        sub_62BAB0(s->bx_4.ptr, g_10037B40, 62, g_1003D580);
    s->res_18 = 15;
    s->size_14 = 0;
    s->bx_4.buf[0] = 0;
}

void sub_79B1D0(int initialize, int priority)
{
    if (priority == 0xffff && initialize == 1)
        tidy(&g_10850698, 0);
    if (priority == 0xffff && initialize == 0)
        tidy(&g_10850698, 1);
}

void sub_79B2BC(void)
{
    sub_79B1D0(0, (unsigned short)-1);
}

void sub_79B2CC(void)
{
    sub_79B1D0(1, (unsigned short)-1);
}
