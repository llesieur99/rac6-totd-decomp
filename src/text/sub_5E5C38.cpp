/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with two tests: it writes seven fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5E5C38`
 * Address  : 0x005E5C38
 * Extent   : 0x005E5C38 .. 0x005E5CF8 (192 bytes, 48 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 192 bytes at
 *            0x005E5C38 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5E5C38.cpp
 *     disc: match: 192 bytes at 0x5E5C38
 *
 * What the code does
 * ------------------
 * It writes one field. It tests `((p1->f_74 | 2) & 1) == 0`: when it
 * holds, it writes four fields and tests again.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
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
 *   `struct sub_5E5C38_s0`, `struct sub_5E5C38_s1`,
 *   `struct sub_5E5C38_s2` stand for what a pointer points to: only the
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_5E5C38` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5E5C38_s0;
struct sub_5E5C38_s1;
struct sub_5E5C38_s2;
struct sub_5E5C38_s0 {
    char pad_0[0x50];
    char *f_50;
};
struct sub_5E5C38_s1 {
    char pad_0[0x6C];
    unsigned int f_6c;
    char pad_70[0x4];
    unsigned short f_74;
};
struct sub_5E5C38_s2 {
    char pad_0[0x2F];
    unsigned char f_2f;
    char pad_30[0x70];
    unsigned char f_a0;
};

extern "C" void sub_5E5C38(struct sub_5E5C38_s0 *p0,
                           struct sub_5E5C38_s1 *p1,
                           struct sub_5E5C38_s2 *p2)
{
    p1->f_74 = (p1->f_74 | 2);
    if (((p1->f_74 | 2) & 1) == 0) {
        char *v0 = p0->f_50;
        p0->f_50 = (char *)(((unsigned int)(v0 + 0xF) & 0xFFFFFFF0) + 0x10);
        p1->f_6c = ((unsigned int)(v0 + 0xF) & 0xFFFFFFF0);
        if (p2->f_2f != 0) {
            char *v1 = p0->f_50;
            p0->f_50 =
                (char *)(((unsigned int)(v1 + 0xF) & 0xFFFFFFF0) + 0x20);
            *(unsigned int *)((((unsigned int)(v0 + 0xF) & 0xFFFFFFF0)
                    + (char *)p0)) =
                        (((unsigned int)(v1 + 0xF) & 0xFFFFFFF0) - p1->f_6c);
        }
        char *v2 = p0->f_50;
        p0->f_50 =
            (char *)((p2->f_a0 << 4)
                    + ((unsigned int)(v2 + 0xF) & 0xFFFFFFF0));
        *(unsigned int *)((((unsigned int)(v0 + 0xF) & 0xFFFFFFF0)
                + (char *)p0) + 0x8) =
                    (((unsigned int)(v2 + 0xF) & 0xFFFFFFF0) - p1->f_6c);
    }
}
