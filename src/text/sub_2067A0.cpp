/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a switch and one test: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_2067A0`
 * Address  : 0x002067A0
 * Extent   : 0x002067A0 .. 0x002068D0 (304 bytes, 76 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11250`, at 0x00011250 (disc)
 * Callee   : `sub_120F0`, at 0x000120F0 (disc)
 * Callee   : `sub_123A0`, at 0x000123A0 (disc)
 * Callee   : `sub_13200`, at 0x00013200 (disc)
 * Callee   : `sub_13730`, at 0x00013730 (disc)
 * Callee   : `sub_2031D0`, at 0x002031D0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008960FC (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 304 bytes at
 *            0x002067A0 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008960FC.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_2067A0.cpp
 *     disc: match: 304 bytes at 0x2067A0, and its TOC entries at 0x8960FC
 *
 * What the code does
 * ------------------
 * It calls `sub_123A0` and `sub_120F0`. It tests a condition: when it
 * holds, it switches on a value.
 *
 * The extent
 * ----------
 * A frame and six calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lfs f13,0x61C4(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds a constant is the constant
 * itself, so the literal of the source is checked bit for bit.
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
 * * The arguments of `sub_2031D0`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_2067A0_s0`, `struct sub_2067A0_s1`,
 *   `struct sub_2067A0_s2`, `struct sub_2067A0_s3`,
 *   `struct sub_2067A0_s4` stand for what a pointer points to: only the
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_2067A0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_2067A0_s0;
struct sub_2067A0_s1;
struct sub_2067A0_s2;
struct sub_2067A0_s3;
struct sub_2067A0_s4;
struct sub_2067A0_s0 {
    unsigned short f_0;
};
struct sub_2067A0_s1 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_2067A0_s2 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_2067A0_s3 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_2067A0_s4 {
    char pad_0[0x4];
    struct sub_2067A0_s3 *f_4;
    char pad_8[0xC];
    unsigned int f_14;
    char pad_18[0x28];
    unsigned int f_40;
    char pad_44[0x8];
    float f_4c;
    float f_50;
    char pad_54[0x10];
    struct sub_2067A0_s1 *f_64;
    char pad_68[0x98];
    float f_100;
    float f_104;
};

extern "C" {
extern float sub_11250(unsigned int, void *, float, float);
extern char *sub_120F0(void *);
extern char *sub_123A0(unsigned int);
extern char *sub_13200(void *);
extern void sub_13730(void *, float);
extern void sub_2031D0(void *);
}

extern "C" void sub_2067A0(struct sub_2067A0_s4 *p0)
{
    char *r0 = sub_123A0((unsigned int)p0->f_4);
    char *r1 = sub_120F0(r0);
    if (((struct sub_2067A0_s0 *)sub_13200(r1))->f_0 == p0->f_40) {
        switch (p0->f_14) {
        case 1: {
            struct sub_2067A0_s1 *v1 = p0->f_64;
            float r6 =
                sub_11250(v1->f_14,
                          (void *)p0->f_40,
                          (p0->f_104 + (p0->f_100 * -0.5f)),
                          p0->f_4c);
            sub_13730(r0, r6);
            ((struct sub_2067A0_s3 *)p0->f_4)->f_68 =
                (((struct sub_2067A0_s3 *)p0->f_4)->f_68 | 0x40000000);
            break;
        }
        case 2: {
            struct sub_2067A0_s2 *v0 = (struct sub_2067A0_s2 *)p0->f_64;
            float r4 =
                sub_11250(v0->f_14, (void *)p0->f_40, p0->f_104, p0->f_50);
            sub_13730(r0, r4);
            break;
        }
        default:
            sub_2031D0(p0);
            break;
        }
    }
}
