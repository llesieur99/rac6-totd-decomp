/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with four tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_14A700`
 * Address  : 0x0014A700
 * Extent   : 0x0014A700 .. 0x0014A7E0 (224 bytes, 56 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_12830`, at 0x00012830 (disc)
 * Callee   : `sub_C11E0`, at 0x000C11E0 (disc)
 * Callee   : `sub_CA580`, at 0x000CA580 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008925BC (disc), the TOC entry it reads
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 224 bytes at
 *            0x0014A700 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008925BC.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_14A700.cpp
 *     disc: match: 224 bytes at 0x14A700, and its TOC entries at 0x8925BC
 *
 * What the code does
 * ------------------
 * It calls `sub_12830`. It tests `r0 != 0`: when it holds, it tests
 * again. It writes two fields.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r8,0x2684(r2)`.  The base is the module descriptor's for this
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
 * * The arguments of `sub_12830`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_C11E0`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r7`, `r9`, `r10` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_14A700_s0`, `struct sub_14A700_s1`,
 *   `struct sub_14A700_s2`, `struct sub_14A700_s3`,
 *   `struct sub_14A700_s4`, `struct sub_14A700_s5` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_14A700` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_14A700_s0;
struct sub_14A700_s1;
struct sub_14A700_s2;
struct sub_14A700_s3;
struct sub_14A700_s4;
struct sub_14A700_s5;
struct sub_14A700_s0 {
    unsigned long long f_0;
    unsigned int f_8;
};
struct sub_14A700_s1 {
    unsigned long long f_0;
    unsigned int f_8;
};
struct sub_14A700_s2 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_14A700_s3 {
    unsigned int f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
struct sub_14A700_s4 {
    char pad_0[0x538];
    unsigned int f_538;
};
struct sub_14A700_s5 {
    char pad_0[0x10];
    struct sub_14A700_s4 *f_10;
};

extern "C" {
extern struct sub_14A700_s3 g_1064FC80[];
extern char *sub_12830(unsigned int);
extern void sub_C11E0(unsigned int, unsigned long long);
extern int sub_CA580(void *, unsigned int);
}

extern "C" void sub_14A700(struct sub_14A700_s5 *p0)
{
    struct sub_14A700_s4 *v0 = p0->f_10;
    unsigned int v1 = v0->f_538;
    struct sub_14A700_s2 *r0 = (struct sub_14A700_s2 *)(sub_12830(v1));
    if (r0 != 0) {
        char *v2 = r0->f_40;
        if (v2 != 0) {
            unsigned int v3 = (unsigned int)p0->f_10;
            int r1 = sub_CA580(v2, v3);
            unsigned int v4 = g_1064FC80->f_10;
            if (v4 >= (r1 & 0xFFFF)) {
                unsigned int v5 = g_1064FC80->f_0;
                unsigned int v6 =
                    *(const unsigned int *)((((r1 & 0xFFFF) * 0x180) + v5)
                            + 0x64);
                if (((((r1 & 0xFFFF) * 0x180) + v5)
                        & (~((int)((v6 - r1) | (r1 - v6)) >> 0x1F))) != 0) {
                    unsigned long long v7 =
                        *(const unsigned long long *)(((((r1 & 0xFFFF)
                                * 0x180) + v5)
                                        & (~((int)((v6 - r1) | (r1 - v6))
                                                >> 0x1F))) + 0x48);
                    unsigned int v8 = (unsigned int)p0->f_10;
                    sub_C11E0(v8, v7);
                }
            }
        }
    }
    char *v9 = (char *)p0->f_10;
    struct sub_14A700_s1 *q0 = (struct sub_14A700_s1 *)((char *)p0 + 0x18);
    struct sub_14A700_s0 *q1 = (struct sub_14A700_s0 *)(v9 + 0x258);
    unsigned int v10 = q1->f_8;
    unsigned long long v11 = q1->f_0;
    q0->f_8 = v10;
    q0->f_0 = v11;
}
