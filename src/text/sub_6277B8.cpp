/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with four tests: it writes 17 fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_6277B8`
 * Address  : 0x006277B8
 * Extent   : 0x006277B8 .. 0x00627870 (184 bytes, 46 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A9430 (disc), the TOC entry it reads
 * Global   : `g_1064F810`, at 0x1064F810 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 184 bytes at
 *            0x006277B8 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A9430.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6277B8.cpp
 *     disc: match: 184 bytes at 0x6277B8, and its TOC entries at 0x8A9430
 *
 * What the code does
 * ------------------
 * It tests `p0->f_c != p1->f_0`: when it holds, it writes one field,
 * tests again and moves its variable on.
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
 * `lwz r6,-0x6A2C(r2)`.  The base is the module descriptor's for this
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6277B8_s0`, `struct sub_6277B8_s1`,
 *   `struct sub_6277B8_s10`, `struct sub_6277B8_s2`,
 *   `struct sub_6277B8_s3`, `struct sub_6277B8_s4`,
 *   `struct sub_6277B8_s5`, `struct sub_6277B8_s6`,
 *   `struct sub_6277B8_s7`, `struct sub_6277B8_s8`,
 *   `struct sub_6277B8_s9` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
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
 * * The name.  `sub_6277B8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6277B8_s0;
struct sub_6277B8_s1;
struct sub_6277B8_s10;
struct sub_6277B8_s2;
struct sub_6277B8_s3;
struct sub_6277B8_s4;
struct sub_6277B8_s5;
struct sub_6277B8_s6;
struct sub_6277B8_s7;
struct sub_6277B8_s8;
struct sub_6277B8_s9;
struct sub_6277B8_s0 {
    struct sub_6277B8_s1 *f_0;
};
struct sub_6277B8_s1 {
    char pad_0[0x8];
    char *f_8;
};
struct sub_6277B8_s10 {
    unsigned int f_0;
};
struct sub_6277B8_s2 {
    char pad_0[0x8];
    char *f_8;
};
struct sub_6277B8_s3 {
    unsigned int f_0;
};
struct sub_6277B8_s4 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_6277B8_s5 {
    char pad_0[0x8];
    unsigned int f_8;
};
struct sub_6277B8_s6 {
    unsigned int f_0;
};
struct sub_6277B8_s7 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_6277B8_s8 {
    char pad_0[0x8];
    unsigned int f_8;
};
struct sub_6277B8_s9 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern "C" {
extern struct sub_6277B8_s0 g_1064F810[];
}

extern "C" void sub_6277B8(struct sub_6277B8_s9 *p0, struct sub_6277B8_s10 *p1)
{
    unsigned int x0;
    if (p0->f_c != p1->f_0) {
        p0->f_c = p1->f_0;
        x0 = 0x1B01;
        if (p1->f_0 == 1) {
            struct sub_6277B8_s2 *v0 = (struct sub_6277B8_s2 *)g_1064F810->f_0;
            struct sub_6277B8_s6 *v1 = (struct sub_6277B8_s6 *)v0->f_8;
            v1->f_0 = 0x81828;
            struct sub_6277B8_s7 *v2 = (struct sub_6277B8_s7 *)v0->f_8;
            v2->f_4 = x0;
            struct sub_6277B8_s8 *v3 = (struct sub_6277B8_s8 *)v0->f_8;
            v3->f_8 = x0;
            char *v4 = v0->f_8;
            v0->f_8 = (v4 + 0xC);
        } else {
            x0 = 0x1B00;
            if (p1->f_0 == 2) {
                struct sub_6277B8_s2 *v5 =
                    (struct sub_6277B8_s2 *)g_1064F810->f_0;
                struct sub_6277B8_s6 *v6 = (struct sub_6277B8_s6 *)v5->f_8;
                v6->f_0 = 0x81828;
                struct sub_6277B8_s7 *v7 = (struct sub_6277B8_s7 *)v5->f_8;
                v7->f_4 = x0;
                struct sub_6277B8_s8 *v8 = (struct sub_6277B8_s8 *)v5->f_8;
                v8->f_8 = x0;
                char *v9 = v5->f_8;
                v5->f_8 = (v9 + 0xC);
            } else {
                x0 = 0x1B02;
                if (p1->f_0 == 0) {
                    struct sub_6277B8_s2 *v10 =
                        (struct sub_6277B8_s2 *)g_1064F810->f_0;
                    struct sub_6277B8_s6 *v11 =
                        (struct sub_6277B8_s6 *)v10->f_8;
                    v11->f_0 = 0x81828;
                    struct sub_6277B8_s7 *v12 =
                        (struct sub_6277B8_s7 *)v10->f_8;
                    v12->f_4 = x0;
                    struct sub_6277B8_s8 *v13 =
                        (struct sub_6277B8_s8 *)v10->f_8;
                    v13->f_8 = x0;
                    char *v14 = v10->f_8;
                    v10->f_8 = (v14 + 0xC);
                } else {
                    struct sub_6277B8_s1 *v15 = g_1064F810->f_0;
                    struct sub_6277B8_s3 *v16 =
                        (struct sub_6277B8_s3 *)v15->f_8;
                    v16->f_0 = 0x81828;
                    struct sub_6277B8_s4 *v17 =
                        (struct sub_6277B8_s4 *)v15->f_8;
                    v17->f_4 = 0x1B02;
                    struct sub_6277B8_s5 *v18 =
                        (struct sub_6277B8_s5 *)v15->f_8;
                    v18->f_8 = 0x1B02;
                    char *v19 = v15->f_8;
                    v15->f_8 = (v19 + 0xC);
                }
            }
        }
    }
}
