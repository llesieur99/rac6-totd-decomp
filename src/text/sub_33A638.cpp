/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a loop and two tests: it calls `sub_252938` and
 * `sub_38A8A0`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_33A638`
 * Address  : 0x0033A638
 * Extent   : 0x0033A638 .. 0x0033A748 (272 bytes, 68 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_252938`, at 0x00252938 (disc)
 * Callee   : `sub_38A8A0`, at 0x0038A8A0 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A105C (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 272 bytes at
 *            0x0033A638 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A105C.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_33A638.cpp
 *     disc: match: 272 bytes at 0x33A638, and its TOC entries at 0x8A105C
 *
 * What the code does
 * ------------------
 * It calls `sub_252938` and `sub_38A8A0`. It runs a round `r1` times:
 * each round, it tests again and moves its variable on. It returns an
 * `unsigned int`.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_252938` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * Its last 4 bytes are a `nop` the assembler writes, and the disc has it
 * before the next function: the compiler aligns on eight bytes the head
 * of a loop and a label only a branch reaches (`.p2align 3`), the
 * function's section takes that alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lfs f9,0x113C(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds a constant is the constant
 * itself, so the literal of the source is checked bit for bit.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 160 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_33A638_s0`, `struct sub_33A638_s1`,
 *   `struct sub_33A638_s2`, `struct sub_33A638_s3` stand for what a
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
 * * The loop.  Its form - `for` when it counts down the count register,
 *   `while` when its test comes first, `do` ... `while` when the first
 *   round runs at once - and the width and signedness of its test are the
 *   code's, and give the disc's layout of the blocks.  Its variables are
 *   the values a round hands to the next, named by their order (`x`); the
 *   authors may have walked the same values another way - an index rather
 *   than a pointer, a count kept apart - that gives the same bytes.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_33A638` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_33A638_s0;
struct sub_33A638_s1;
struct sub_33A638_s2;
struct sub_33A638_s3;
struct sub_33A638_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_33A638_s1 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_33A638_s2 {
    char pad_0[0x64];
    unsigned int f_64;
};
struct sub_33A638_s3 {
    char pad_0[0x14];
    char *f_14;
};

extern "C" {
extern void sub_252938(void *, int, int);
extern unsigned int sub_38A8A0(int, void *, int, int);
}

extern "C" unsigned int sub_33A638(struct sub_33A638_s3 *p0)
{
    char l0[16];
    sub_252938(l0, 0, 8);
    unsigned int r1 = sub_38A8A0(3, l0, 2, 0);
    float x8 = 999999.0f;
    int x13 = 0;
    char *x21 = l0;
    unsigned int i0;
    for (i0 = 0; i0 < r1; i0++) {
        struct sub_33A638_s2 *v0 = *(struct sub_33A638_s2 *const *)x21;
        struct sub_33A638_s1 *q0 = (struct sub_33A638_s1 *)((char *)v0 + 0x30);
        if (v0 != 0) {
            char *v1 = p0->f_14;
            struct sub_33A638_s0 *q1 = (struct sub_33A638_s0 *)(v1 + 0x30);
            if (x8 > (((q0->f_8 - q1->f_8) * (q0->f_8 - q1->f_8))
                    + (((q0->f_0 - q1->f_0) * (q0->f_0 - q1->f_0))
                            + ((q0->f_4 - q1->f_4) * (q0->f_4 - q1->f_4))))) {
                x8 =
                    (((q0->f_8 - q1->f_8) * (q0->f_8 - q1->f_8))
                            + (((q0->f_0 - q1->f_0) * (q0->f_0 - q1->f_0))
                                    + ((q0->f_4 - q1->f_4)
                                            * (q0->f_4 - q1->f_4))));
                x13 = v0->f_64;
            }
        }
        x21 += 4;
    }
    return x13;
}
