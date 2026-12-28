/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_ED988`
 * Address  : 0x000ED988
 * Extent   : 0x000ED988 .. 0x000EDAA8 (288 bytes, 72 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_134F0`, at 0x000134F0 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00890C38 (disc), the first of the three TOC entries it reads
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 288 bytes at
 *            0x000ED988 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x00890C38.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_ED988.cpp
 *     disc: match: 288 bytes at 0xED988, and its TOC entries at 0x890C38
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it tests again. It returns an
 * `int`.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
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
 * `lwz r9,0xD00(r2)`.  The base is the module descriptor's for this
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
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The language.  The file is C++, where a comparison is a `bool`: the
 *   compiler computes it in a register, without a branch, then converts
 *   it.  The same statements in C fail, for a comparison is an `int`
 *   there; a conversion to `_Bool` written in C may give the same bytes
 *   (docs/COMPILER.md, a comparison used as a value).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_ED988_s0`, `struct sub_ED988_s1`, `struct sub_ED988_s2`,
 *   `struct sub_ED988_s3`, `struct sub_ED988_s4`, `struct sub_ED988_s5`,
 *   `struct sub_ED988_s6` stand for what a pointer points to: only the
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
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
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
 * * The name.  `sub_ED988` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_ED988_s0;
struct sub_ED988_s1;
struct sub_ED988_s2;
struct sub_ED988_s3;
struct sub_ED988_s4;
struct sub_ED988_s5;
struct sub_ED988_s6;
struct sub_ED988_s0 {
    int f_0;
};
struct sub_ED988_s1 {
    int f_0;
};
struct sub_ED988_s2 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_ED988_s3 {
    struct sub_ED988_s5 *f_0;
    char pad_4[0x4F0];
    int f_4f4;
    char pad_4f8[0x315];
    unsigned char f_80d;
};
struct sub_ED988_s4 {
    struct sub_ED988_s2 *f_0;
};
struct sub_ED988_s5 {
    char pad_0[0x18];
    char *f_18;
};
struct sub_ED988_s6 {
    char pad_0[0x10];
    struct sub_ED988_s4 *f_10;
    char pad_14[0x94];
    float f_a8;
};

extern "C" {
extern struct sub_ED988_s0 g_10723AC4[];
extern struct sub_ED988_s1 g_10723AC8[];
extern unsigned char sub_134F0(void *, float, float);
extern unsigned char sub_BEE48(unsigned int, int, int);
}

extern "C" int sub_ED988(struct sub_ED988_s6 *p0)
{
    unsigned char z = 0;
    struct sub_ED988_s3 *v0 = (struct sub_ED988_s3 *)p0->f_10;
    if (!((!(v0 != 0 && v0->f_4f4 >= 0 && g_10723AC4->f_0 > v0->f_4f4
            && ((v0->f_4f4 << 4) + g_10723AC8->f_0) != 0))
            || sub_134F0((void *)((v0->f_4f4 << 4)
            + g_10723AC8->f_0), p0->f_a8, 0.0001f) == 0)) {
        if (v0->f_80d != 0) {
            struct sub_ED988_s5 *v1 = v0->f_0;
            char *v2 = v1->f_18;
            ((void (*)(void *, int))v2)(v0, 8);
        } else {
            struct sub_ED988_s4 *v3 = p0->f_10;
            struct sub_ED988_s2 *v4 = v3->f_0;
            char *v5 = v4->f_58;
            int r2 = ((int (*)(void *, int))v5)(v3, 8);
            unsigned char r3 = sub_BEE48((unsigned int)p0->f_10, (int)r2, 1);
            z = (unsigned char)r3;
        }
    }
    return z;
}
