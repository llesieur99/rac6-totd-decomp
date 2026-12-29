/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with two tests: it writes five fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_4D7E0`
 * Address  : 0x0004D7E0
 * Extent   : 0x0004D7E0 .. 0x0004D8D4 (244 bytes, 61 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x0088A144 (disc), the TOC entry it reads
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 244 bytes at
 *            0x0004D7E0 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x0088A144.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_4D7E0.cpp
 *     disc: match: 244 bytes at 0x4D7E0, and its TOC entries at 0x88A144
 *
 * What the code does
 * ------------------
 * It looks an entry up in a table by its handle, with a routine the
 * compiler put in line. It tests `(p0->f_75c & 0x200000) == 0`: when it
 * holds, it writes three fields and tests again.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r6,-0x5DF4(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a global is
 * relocated to the global, which the link places at its disc address.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The language.  The file is C++, as the game's own files are where
 *   this function lies: classes and their destructors are found all
 *   around it, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The routine in line.  `sub_4D7E0_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_4D7E0_table` and `struct sub_4D7E0_item`, and the fields
 *   the code does not reach are not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_4D7E0_s0`, `struct sub_4D7E0_s1`, `struct sub_4D7E0_s2`,
 *   `struct sub_4D7E0_s3`, `struct sub_4D7E0_s4`, `struct sub_4D7E0_s5`,
 *   `struct sub_4D7E0_s6`, `struct sub_4D7E0_s7`, `struct sub_4D7E0_s8`
 *   stand for what a pointer points to: only the fields the code reaches
 *   are written, at their offsets, named by them, with padding between
 *   them; the rest of the layout is unknown.  The code reaches the fields
 *   through the structure because the compiler then keeps each field's
 *   offset in the load or store that uses it, as the disc does; a byte
 *   pointer plus an offset makes it compute the address apart when the
 *   code reaches the same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_4D7E0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_4D7E0_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_4D7E0_table {
    struct sub_4D7E0_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_4D7E0_s0;
struct sub_4D7E0_s1;
struct sub_4D7E0_s2;
struct sub_4D7E0_s3;
struct sub_4D7E0_s4;
struct sub_4D7E0_s5;
struct sub_4D7E0_s6;
struct sub_4D7E0_s7;
struct sub_4D7E0_s8;
struct sub_4D7E0_s0 {
    char pad_0[0x4];
    unsigned char f_4;
};
struct sub_4D7E0_s1 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_4D7E0_s2 {
    char pad_0[0x6C];
    struct sub_4D7E0_s0 *f_6c;
};
struct sub_4D7E0_s3 {
    char pad_0[0x4];
    unsigned char f_4;
};
struct sub_4D7E0_s4 {
    char pad_0[0x54];
    struct sub_4D7E0_s7 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_4D7E0_s5 {
    char pad_0[0x54];
    struct sub_4D7E0_s1 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_4D7E0_s6 {
    char pad_0[0x54];
    struct sub_4D7E0_s2 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_4D7E0_s7 {
    char pad_0[0x68];
    unsigned int f_68;
    struct sub_4D7E0_s3 *f_6c;
};
struct sub_4D7E0_s8 {
    char pad_0[0x14];
    struct sub_4D7E0_s6 *f_14;
    char pad_18[0x730];
    unsigned int f_748;
    char pad_74c[0x10];
    unsigned int f_75c;
};

extern "C" {
extern struct sub_4D7E0_table g_1064FC80[];
}

static inline char *sub_4D7E0_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_4D7E0_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_4D7E0(struct sub_4D7E0_s8 *p0)
{
    if ((p0->f_75c & 0x200000) == 0) {
        p0->f_75c = ((p0->f_75c & 0xFFEFFFFF) | 0x200000);
        struct sub_4D7E0_s5 *v0 = (struct sub_4D7E0_s5 *)p0->f_14;
        struct sub_4D7E0_s1 *v1 = v0->f_54;
        v0->f_118 =
            (v0->f_118
                    & (~((unsigned long long)(((unsigned long long)1
                            << v1->f_68) - 1) << 1)));
        struct sub_4D7E0_s6 *v2 = p0->f_14;
        v2->f_118 = (v2->f_118 | ((unsigned long long)1 << ((struct
            sub_4D7E0_s0 *)(((struct sub_4D7E0_s2 *)v2->f_54)->f_6c))->f_4));
        struct sub_4D7E0_s4 *v5 =
            (struct sub_4D7E0_s4 *)(sub_4D7E0_find(p0->f_748));
        if (v5 != 0) {
            struct sub_4D7E0_s7 *v6 = v5->f_54;
            unsigned long long t1 = v5->f_118;
            unsigned int t0 = v6->f_68;
            v5->f_118 =
                (t1
                        & (~((unsigned long long)(((unsigned long long)1
                                << t0) - 1) << 1)));
            struct sub_4D7E0_s3 *v7 = v6->f_6c;
            v5->f_118 =
                ((t1
                        & (~((unsigned long long)(((unsigned long long)1
                                << t0) - 1) << 1)))
                                        | ((unsigned long long)1 << v7->f_4));
        }
    }
}
