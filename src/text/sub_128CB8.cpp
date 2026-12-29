/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls seven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_128CB8`
 * Address  : 0x00128CB8
 * Extent   : 0x00128CB8 .. 0x00128E48 (400 bytes, 100 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_125D0`, at 0x000125D0 (disc)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_186EE0`, at 0x00186EE0 (disc)
 * Callee   : `sub_187220`, at 0x00187220 (disc)
 * Callee   : `sub_188A68`, at 0x00188A68 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00891DD4, 0x00891DD8, 0x00891DDC, 0x00891DE0 (disc),
 *            the slots of the four TOC entries it reads
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 400 bytes at
 *            0x00128CB8 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_128CB8.cpp
 *     disc: match: 400 bytes at 0x128CB8, and its TOC entries at 0x891DD4,
 *       0x891DD8, 0x891DDC, 0x891DE0
 *
 * What the code does
 * ------------------
 * It calls `sub_188A68`. It tests `p0->f_5038 != 3`: when it holds, it
 * tests again; otherwise it calls `sub_125D0` and `sub_13960` and
 * `sub_14000`, writes two fields and tests again.
 *
 * The extent
 * ----------
 * A frame and seven calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).  Its last 4 bytes are a `nop` the assembler writes, and
 * the disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lfs f2,0x1EA8(r2)`; they follow each other, but the code first reads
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
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds a constant is the constant itself, so the literal
 * of the source is checked bit for bit.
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
 * * The arguments of `sub_186EE0`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_128CB8_s0`, `struct sub_128CB8_s1`,
 *   `struct sub_128CB8_s2`, `struct sub_128CB8_s3`,
 *   `struct sub_128CB8_s4` stand for what a pointer points to: only the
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
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_128CB8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_128CB8_s0;
struct sub_128CB8_s1;
struct sub_128CB8_s2;
struct sub_128CB8_s3;
struct sub_128CB8_s4;
struct sub_128CB8_s0 {
    char pad_0[0x34];
    float f_34;
};
struct sub_128CB8_s1 {
    char pad_0[0x18];
    char *f_18;
};
struct sub_128CB8_s2 {
    char pad_0[0x14];
    struct sub_128CB8_s0 *f_14;
};
struct sub_128CB8_s3 {
    struct sub_128CB8_s1 *f_0;
};
struct sub_128CB8_s4 {
    char pad_0[0x4];
    unsigned int f_4;
    char pad_8[0x8];
    struct sub_128CB8_s3 *f_10;
    float f_14;
    char pad_18[0x5020];
    unsigned int f_5038;
    float f_503c;
};

extern "C" {
extern char g_10731DA0[];
extern float sub_125D0(void *, float, float);
extern void sub_13960(unsigned int);
extern unsigned char sub_14000(void *, void *, float);
extern void sub_186EE0(void *, int);
extern void sub_187220(void *, unsigned int, float, float, int);
extern void sub_188A68(void *);
}

extern "C" void sub_128CB8(struct sub_128CB8_s4 *p0)
{
    char *q0 = (char *)p0 + 0x30;
    sub_188A68(q0);
    if (p0->f_5038 != 3) {
        if (p0->f_5038 == 1) {
            sub_187220(q0, (unsigned int)p0->f_10, 1.0f, 0.02f, 1);
        }
    } else {
        struct sub_128CB8_s2 *v0 = (struct sub_128CB8_s2 *)p0->f_10;
        struct sub_128CB8_s0 *v1 = v0->f_14;
        float v2 = v1->f_34;
        float r2 = sub_125D0(g_10731DA0, 5.0f, 1.0f);
        v1->f_34 = (v2 + r2);
        sub_13960(p0->f_4);
        char *q1 = (char *)p0 + 0x14;
        unsigned char r4 = sub_14000(g_10731DA0, q1, 1.0f);
        if (r4 != 0) {
            sub_186EE0(q0, 7);
            struct sub_128CB8_s3 *v3 = p0->f_10;
            struct sub_128CB8_s1 *v4 = v3->f_0;
            char *v5 = v4->f_18;
            ((void (*)(void *))v5)(v3);
        }
        p0->f_503c = p0->f_14;
    }
}
