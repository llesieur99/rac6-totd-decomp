/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with five tests: it calls ten functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0020CFD0
 * Extent   : 0x0020CFD0 .. 0x0020D148 (376 bytes, 94 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11520`, at 0x00011520 (disc)
 * Callee   : `sub_120F0`, at 0x000120F0 (disc)
 * Callee   : `sub_123A0`, at 0x000123A0 (disc)
 * Callee   : `sub_12C70`, at 0x00012C70 (disc)
 * Callee   : `sub_13200`, at 0x00013200 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_13860`, at 0x00013860 (disc)
 * Callee   : `sub_13930`, at 0x00013930 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00896654 (disc), the first of the three TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 376 bytes at
 *            0x0020CFD0 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x00896654.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_20CFD0.c
 *     disc: match: 376 bytes at 0x20CFD0, and its TOC entries at 0x896654
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it calls `sub_11520` and tests
 * again.
 *
 * The extent
 * ----------
 * A frame and ten calls.  The start is in the module descriptor; the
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
 * The function reads three entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lfs f1,0x6724(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes three four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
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
 * * The arguments of `sub_10DC0`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6` is its own.
 * * The arguments of `sub_11520`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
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
 * * The name.  `sub_20CFD0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern int sub_10DC0(char *);
extern void sub_11230(char *, char *, float, float, float);
extern char *sub_11520(char *);
extern char *sub_120F0(char *);
extern char *sub_123A0(char *);
extern char *sub_12C70(char *);
extern char *sub_13200(char *);
extern char *sub_13670(char *);
extern float sub_13860(char *);
extern void sub_13930(unsigned int, char *, char *, char *);

void sub_20CFD0(char *p0, char *p1)
{
    char *q0 = p1 + 0x1E00;
    if ((*(const unsigned int *)(p0 + 0x14) - 0x1) <= 1) {
        char *r0 = sub_11520(q0);
        if (r0 != 0
                && *(const unsigned int *)((*(char *const *)(r0
                + 0x30))) == 0) {
            char *v0 = *(char *const *)(r0 + 0x14);
            int r1 = sub_10DC0(v0);
            if (r1 != 4) {
                char *v1 = *(char *const *)(p1 + 0x14);
                char *r2 = sub_123A0(v1);
                char *r3 = sub_120F0(r2);
                char *r4 = sub_13200(r3);
                if (*(const unsigned short *)r4 == *(const unsigned int *)(p0
                        + 0x40)) {
                    float r5 = sub_13860(r2);
                    char *r6 = sub_13670(r3);
                    if (!(*(const float *)(r6 + 0x10) <= r5)) {
                        char *r7 = sub_12C70(v1);
                        char *v2 = *(char *const *)(v0 + 0x54);
                        char *v3 = *(char *const *)(v2 + 0x40);
                        char *q1 = v3 + 0x80;
                        sub_11230(v0, q1, 0.0f, 1.0f, 0.05f);
                        char *r9 = sub_12C70(v0);
                        sub_13930(*(const unsigned int *)(v1 + 0x94),
                                  r7,
                                  r9,
                                  v0);
                    }
                }
            }
        }
    }
}
