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
 * Symbol   : `sub_6E2E6C`
 * Address  : 0x006E2E6C
 * Extent   : 0x006E2E6C .. 0x006E2FF8 (396 bytes, 99 instructions)
 * Symbol   : `sub_6E2FF8`
 * Address  : 0x006E2FF8
 * Extent   : 0x006E2FF8 .. 0x006E3008 (16 bytes, 4 instructions)
 * Callee   : `sub_6E08BC`, at 0x006E08BC (disc)
 * Callee   : `sub_6E5B6C`, at 0x006E5B6C (disc)
 * Callee   : `sub_6E0904`, at 0x006E0904 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor gives
 * Slots    : 0x008AB054, 0x008AB060, 0x008AB064, 0x008AB068 (disc)
 * Global   : `g_100E75AC`, at 0x100E75AC (disc)
 * Global   : `g_1088721C`, at 0x1088721C (disc)
 * Global   : `g_10734E24`, at 0x10734E24 (disc)
 * Global   : `g_10734E00`, at 0x10734E00 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $)
 * Flags    : -O2 -falign-functions=4 -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 412 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_6E2E6C` checks 192 entries and dispatches callbacks for masked nodes.
 * * `sub_6E2FF8` stores a halfword and calls `sub_6E2E6C` with bit 16 set.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  The functions lie in the range docs/COMPILER.md
 *   gives GCC 4.0.2, and the same file with GCC 4.1.1 does not
 *   reproduce them.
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

struct sub_6E2E6C_node {
    unsigned char : 3;
    unsigned char type : 5;
    char pad_1[0x21];
    unsigned char f_22;
    signed char f_23;
    char pad_24[0xA4];
    struct sub_6E2E6C_node *f_c8;
};

struct sub_6E2E6C_entry {
    struct sub_6E2E6C_node *f_0;
    char pad_4[0xB];
    signed char f_f;
    char pad_10[0x50];
    unsigned int f_60;
};

struct sub_6E2E6C_cb {
    char pad_0[0x5C];
    void (*f_5c)(struct sub_6E2E6C_node *);
};

extern unsigned short g_100E75AC[];
extern struct sub_6E2E6C_entry g_1088721C[];
extern struct sub_6E2E6C_node *g_10734E24[];
extern struct sub_6E2E6C_cb *g_10734E00[];

extern void sub_6E08BC(int, int);
extern void sub_6E5B6C(int, int);
extern void sub_6E0904(void);

void sub_6E2E6C(unsigned int mask)
{
    int i;
    struct sub_6E2E6C_entry *e;
    struct sub_6E2E6C_node *p;

    sub_6E08BC(1, 0x8A);
    e = g_1088721C;
    for (i = 0; i < 192; i++, e++) {
        if (e->f_0 != 0 && (e->f_0->f_22 & 2))
            continue;
        /* The TOC points four bytes into the first 100-byte record. */
        unsigned int state = *(const unsigned int *)((unsigned int)e - 4);
        if (state != 1 && state != 4)
            continue;
        if (((1 << e->f_f) & mask) || (mask & 0x10000))
            sub_6E5B6C(i, 0);
    }
    p = *g_10734E24;
    while (p != 0) {
        if ((1 << p->f_23) & mask) {
            struct sub_6E2E6C_cb *cb = g_10734E00[p->type];
            if (cb != 0 && cb->f_5c != 0)
                cb->f_5c(p);
        }
        p = p->f_c8;
    }
    sub_6E0904();
}

void sub_6E2FF8(unsigned short p0)
{
    g_100E75AC[0] = p0;
    sub_6E2E6C(0x10000);
}
