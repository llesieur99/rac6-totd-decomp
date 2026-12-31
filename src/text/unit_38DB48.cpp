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
 * Symbol   : `sub_38DB48`
 * Address  : 0x0038DB48
 * Extent   : 0x0038DB48 .. 0x0038DB84 (60 bytes, 15 instructions)
 * Symbol   : `sub_38DB88`
 * Address  : 0x0038DB88
 * Extent   : 0x0038DB88 .. 0x0038DC20 (152 bytes, 38 instructions)
 * Symbol   : `sub_38DC20`
 * Address  : 0x0038DC20
 * Extent   : 0x0038DC20 .. 0x0038DC68 (72 bytes, 18 instructions)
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
 * of the European disc, 284 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_38DB48`.  Clears the bit corresponding to `(p1 - p0) >> 4` in the
 *   bitmap at `p0 + 0x8000` (indexed from 2047 downward in 64-bit words).
 * * `sub_38DB88`.  Drains 16 singly linked bucket lists at `p1`, clearing
 *   each bucket head and calling `sub_38DB48` on every node through the
 *   inline `free_list`.
 * * `sub_38DC20`.  Calls `sub_38DB88(p0, p0->f_8180)` and swaps `f_8180` and
 *   `f_8184`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 3 functions differs).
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

struct sub_38DB88_node {
    char pad_0[8];
    struct sub_38DB88_node *next;
};

struct sub_38DB88_s0 {
    char pad_0[0x8000];
    unsigned long long bitmap[1];
    char pad_8008[0x178];
    struct sub_38DB88_node **f_8180;
    struct sub_38DB88_node **f_8184;
};

extern "C" {
void sub_38DB48(struct sub_38DB88_s0 *p0, struct sub_38DB88_node *p1);
void sub_38DB88(struct sub_38DB88_s0 *p0, struct sub_38DB88_node **p1);
void sub_38DC20(struct sub_38DB88_s0 *p0);
}

extern "C" void sub_38DB48(struct sub_38DB88_s0 *p0, struct sub_38DB88_node *p1)
{
    unsigned int idx = 2047 - (((int)((char *)p1 - (char *)p0)) >> 4);
    unsigned long long *slot = &p0->bitmap[idx >> 6];
    *slot &= ~(1ULL << (idx & 63));
}

static inline void free_list(struct sub_38DB88_s0 *p0, struct sub_38DB88_node *n)
{
    while (n) {
        struct sub_38DB88_node *next = n->next;
        sub_38DB48(p0, n);
        n = next;
    }
}

extern "C" void sub_38DB88(struct sub_38DB88_s0 *p0, struct sub_38DB88_node **p1)
{
    int i;
    for (i = 0; i < 16; i++) {
        struct sub_38DB88_node *head = p1[i];
        p1[i] = 0;
        free_list(p0, head);
    }
}

extern "C" void sub_38DC20(struct sub_38DB88_s0 *p0)
{
    struct sub_38DB88_node **v0 = p0->f_8180;
    sub_38DB88(p0, v0);
    p0->f_8180 = p0->f_8184;
    p0->f_8184 = v0;
}
