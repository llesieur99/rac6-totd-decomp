/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls a function through a pointer.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_220C48`
 * Address  : 0x00220C48
 * Extent   : 0x00220C48 .. 0x00220D84 (316 bytes, 79 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00896C90, 0x00896C94 (disc),
 *            the slots of the two TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 316 bytes at
 *            0x00220C48 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entries
 * at their slots and the TOC base at the disc's; the code is compared
 * with the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_220C48.cpp
 *     disc: match: 316 bytes at 0x220C48, and its TOC entries at 0x896C90,
 *       0x896C94
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it calls a function through a
 * pointer and tests again. It tests `q0->f_c >= 1.0f`: when it holds, it
 * calls a function through a pointer and returns `(unsigned char)r1`. It
 * returns an `int`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  A call through a pointer owes
 * nothing to the link step: the pointer is the address of the function's
 * descriptor, `bctrl` jumps to the address in its first word with its
 * second in `r2`, the callee's TOC, and the caller's TOC waits in its
 * save slot at `0x28(r1)`, where the compiler stores it before the call
 * and loads it back after (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lfs f0,0x6D5C(r2)`; they follow each other, but the code first reads
 * them in another order than the disc lays them.  The compiler writes a
 * file's entries in the order of their first use, so another function of
 * the game's file reads one of them first, or the compiler's order of
 * their first use is not the code's.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * each slot is the base plus a displacement of the code, the `Slots`
 * line.  The gate compiles the file to the compiler's assembly, gives
 * each entry (`.tc32`) a section of its own, and links each at the slot
 * of the `Slots` line that holds its value on the disc, one slot each;
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds a constant is the
 * constant itself, so the literal of the source is checked bit for bit.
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
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_220C48_s0`, `struct sub_220C48_s1`,
 *   `struct sub_220C48_s2`, `struct sub_220C48_s3`,
 *   `struct sub_220C48_s4`, `struct sub_220C48_s5`,
 *   `struct sub_220C48_s6`, `struct sub_220C48_s7`,
 *   `struct sub_220C48_s8` stand for what a pointer points to: only the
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
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The name.  `sub_220C48` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_220C48_s0;
struct sub_220C48_s1;
struct sub_220C48_s2;
struct sub_220C48_s3;
struct sub_220C48_s4;
struct sub_220C48_s5;
struct sub_220C48_s6;
struct sub_220C48_s7;
struct sub_220C48_s8;
struct sub_220C48_s0 {
    char *f_0;
    char *f_4;
    char pad_8[0x4];
    float f_c;
};
struct sub_220C48_s1 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_220C48_s2 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_220C48_s3 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_220C48_s4 {
    char pad_0[0x7C];
    char *f_7c;
};
struct sub_220C48_s5 {
    struct sub_220C48_s7 *f_0;
};
struct sub_220C48_s6 {
    struct sub_220C48_s4 *f_0;
};
struct sub_220C48_s7 {
    char pad_0[0x7C];
    char *f_7c;
};
struct sub_220C48_s8 {
    char pad_0[0x4];
    char *f_4;
    char pad_8[0xC];
    struct sub_220C48_s6 *f_14;
};

extern "C" int sub_220C48(struct sub_220C48_s8 *p0)
{
    struct sub_220C48_s5 *v0 = (struct sub_220C48_s5 *)p0->f_14;
    char *v1 = p0->f_4;
    struct sub_220C48_s0 *q0 = (struct sub_220C48_s0 *)((char *)v0 + 0x2128);
    struct sub_220C48_s1 *q1 = (struct sub_220C48_s1 *)(v1 + 0x30);
    char *v2 = q0->f_4;
    char *v3 = q0->f_0;
    struct sub_220C48_s3 *q2 = (struct sub_220C48_s3 *)(v2 + 0x30);
    struct sub_220C48_s2 *q3 = (struct sub_220C48_s2 *)(v3 + 0x30);
    if ((((q1->f_8 - q2->f_8) * (q2->f_8 - q3->f_8))
            + (((q1->f_0 - q2->f_0) * (q2->f_0 - q3->f_0))
                    + ((q1->f_4 - q2->f_4) * (q2->f_4 - q3->f_4)))) > 0.0f) {
        struct sub_220C48_s7 *v4 = v0->f_0;
        char *v5 = v4->f_7c;
        unsigned char r0 = ((unsigned char (*)(void *, int))v5)(v0, 0x1D7);
        if (r0 != 0) {
            return 1;
        }
    }
    if (q0->f_c >= 1.0f) {
        struct sub_220C48_s6 *v6 = p0->f_14;
        struct sub_220C48_s4 *v7 = v6->f_0;
        char *v8 = v7->f_7c;
        unsigned char r1 = ((unsigned char (*)(void *, int))v8)(v6, 0x1D7);
        return (unsigned char)r1;
    }
    return 0;
}
