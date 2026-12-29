/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with five tests: it calls eight functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_22EFD8`
 * Address  : 0x0022EFD8
 * Extent   : 0x0022EFD8 .. 0x0022F160 (392 bytes, 98 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_104A0`, at 0x000104A0 (disc)
 * Callee   : `sub_10790`, at 0x00010790 (disc)
 * Callee   : `sub_10D40`, at 0x00010D40 (disc)
 * Callee   : `sub_11500`, at 0x00011500 (disc)
 * Callee   : `sub_12630`, at 0x00012630 (disc)
 * Callee   : `sub_12AD0`, at 0x00012AD0 (disc)
 * Callee   : `sub_13180`, at 0x00013180 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008973C4 (disc), the first of the three TOC entries it reads
 * Global   : `g_1036BAB0`, at 0x1036BAB0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 392 bytes at
 *            0x0022EFD8 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008973C4.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_22EFD8.cpp
 *     disc: match: 392 bytes at 0x22EFD8, and its TOC entries at 0x8973C4
 *
 * What the code does
 * ------------------
 * It calls `sub_12AD0` and `sub_11500`. It tests `r1 != 0`: when it
 * holds, it calls `sub_104A0` and `sub_12630` and tests again.
 *
 * The extent
 * ----------
 * A frame and eight calls.  The start is in the module descriptor; the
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
 * The function reads three entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r12,0x748C(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes three four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds a constant is the constant itself, so the literal
 * of the source is checked bit for bit.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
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
 * * The arguments of `sub_10D40`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
 * * The arguments of `sub_12AD0`.  The code hands it one, more than the
 *   none its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r3` before the call, and
 *   the compiler keeps no value nothing uses.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_22EFD8_s0`, `struct sub_22EFD8_s1`,
 *   `struct sub_22EFD8_s2`, `struct sub_22EFD8_s3`,
 *   `struct sub_22EFD8_s4`, `struct sub_22EFD8_s5`,
 *   `struct sub_22EFD8_s6` stand for what a pointer points to: only the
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
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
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
 * * The name.  `sub_22EFD8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_22EFD8_s0;
struct sub_22EFD8_s1;
struct sub_22EFD8_s2;
struct sub_22EFD8_s3;
struct sub_22EFD8_s4;
struct sub_22EFD8_s5;
struct sub_22EFD8_s6;
struct sub_22EFD8_s0 {
    char pad_0[0x165];
    unsigned char f_165;
};
struct sub_22EFD8_s1 {
    struct sub_22EFD8_s3 *f_0;
    char pad_4[0x28];
    unsigned int f_2c;
    unsigned int f_30;
};
struct sub_22EFD8_s2 {
    float f_0;
};
struct sub_22EFD8_s3 {
    char pad_0[0x4C];
    char *f_4c;
};
struct sub_22EFD8_s4 {
    char pad_0[0x3C];
    char *f_3c;
};
struct sub_22EFD8_s5 {
    struct sub_22EFD8_s4 *f_0;
};
struct sub_22EFD8_s6 {
    char pad_0[0x14];
    char *f_14;
};

extern "C" {
extern struct sub_22EFD8_s2 g_1036BAB0[];
extern unsigned char sub_104A0(unsigned int);
extern unsigned char sub_10790(void *, int, float);
extern unsigned char sub_10D40(void *);
extern char *sub_11500(void *);
extern int sub_12630(void *, int);
extern void sub_12AD0(void *);
extern unsigned char sub_13180(void *, int, float);
}

extern "C" void sub_22EFD8(struct sub_22EFD8_s6 *p0)
{
    sub_12AD0(p0);
    char *v0 = p0->f_14;
    struct sub_22EFD8_s0 *q0 = (struct sub_22EFD8_s0 *)(v0 + 0x1E00);
    struct sub_22EFD8_s1 *r1 = (struct sub_22EFD8_s1 *)(sub_11500(q0));
    if (r1 != 0) {
        unsigned int v1 = r1->f_30;
        char *v2 = p0->f_14;
        unsigned char r2 = sub_104A0(r1->f_2c);
        int r3 = sub_12630((void *)v1, (unsigned char)r2);
        if (r3 != 1 && q0->f_165 != 0) {
            struct sub_22EFD8_s5 *v3 = (struct sub_22EFD8_s5 *)p0->f_14;
            struct sub_22EFD8_s4 *v4 = v3->f_0;
            char *v5 = v4->f_3c;
            unsigned char r4 = ((unsigned char (*)(void *))v5)(v3);
            if (r4 == 0) {
                unsigned char r5 = sub_10D40(q0);
                if (r5 == 0) {
                    char *q1 = v2 + 0x2C;
                    if (g_1036BAB0->f_0 > 0.25f) {
                        struct sub_22EFD8_s3 *v6 = r1->f_0;
                        char *v7 = v6->f_4c;
                        unsigned char r6 = sub_10790(q1, 2, -1.0f);
                        unsigned char r7 = sub_13180(q1, 2, -1.0f);
                        ((void (*)(void *, int, int, int))v7)(r1,
                         (unsigned char)r6,
                         (unsigned char)r7,
                         0);
                    }
                }
            }
        }
    }
}
