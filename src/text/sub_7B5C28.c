/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a loop and one test: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007B5C28
 * Extent   : 0x007B5C28 .. 0x007B5D1C (244 bytes, 61 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_7D53AC`, at 0x007D53AC (disc)
 * Callee   : `sub_7D5458`, at 0x007D5458 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC2FC (disc), the TOC entry it reads
 * Global   : `g_108508C0`, at 0x108508C0 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 244 bytes at
 *            0x007B5C28 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008AC2FC.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7B5C28.c
 *     disc: match: 244 bytes at 0x7B5C28, and its TOC entries at 0x8AC2FC
 *
 * What the code does
 * ------------------
 * It calls `sub_7D5458`. It runs rounds, the first one at once, while
 * `x10 != 0` holds after the round: each round, it writes two fields,
 * tests again and moves its variables on. It calls `sub_7D53AC`.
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
 * (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r26,-0x3B60(r2)`.  The base is the module descriptor's for this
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
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_7B5C28_s0`, `struct sub_7B5C28_s1`,
 *   `struct sub_7B5C28_s2`, `struct sub_7B5C28_s3` stand for what a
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
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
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
 * * The name.  `sub_7B5C28` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_7B5C28_s0;
struct sub_7B5C28_s1;
struct sub_7B5C28_s2;
struct sub_7B5C28_s3;
struct sub_7B5C28_s0 {
    struct sub_7B5C28_s1 *f_0;
};
struct sub_7B5C28_s1 {
    struct sub_7B5C28_s2 *f_0;
};
struct sub_7B5C28_s2 {
    char pad_0[0x4];
    char *f_4;
};
struct sub_7B5C28_s3 {
    char pad_0[0x114];
    unsigned int f_114;
};

extern struct sub_7B5C28_s0 g_108508C0[];
extern void sub_7D53AC(char *);
extern void sub_7D5458(char *);

void sub_7B5C28(struct sub_7B5C28_s3 *p0)
{
    char *q0 = (char *)p0 + 0xF0;
    sub_7D5458(q0);
    char *x10 = 3;
    char *x11 = ((char *)p0 + 0x118);
    do {
        char *v0 = *(char *const *)x11;
        if (v0 != 0) {
            struct sub_7B5C28_s1 *v1 = g_108508C0->f_0;
            struct sub_7B5C28_s2 *v2 = v1->f_0;
            char *v3 = v2->f_4;
            ((void (*)(char *, char *, char *, int, int))v3)(v1,
             v0,
             ((p0->f_114 | 0x10640000) | 0x100),
             0,
             0);
        }
        *(unsigned int *)x11 = 0;
        *(unsigned int *)(x11 + 0x14) = 0;
        x10 -= 1;
        x11 += 0x20;
    } while (x10 != 0);
    sub_7D53AC(q0);
}
