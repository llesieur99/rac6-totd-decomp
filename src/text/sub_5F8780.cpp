/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls `sub_5F5ED0`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5F8780`
 * Address  : 0x005F8780
 * Extent   : 0x005F8780 .. 0x005F8818 (152 bytes, 38 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5F5ED0`, at 0x005F5ED0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 152 bytes at
 *            0x005F8780 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5F8780.cpp
 *     disc: match: 152 bytes at 0x5F8780
 *
 * What the code does
 * ------------------
 * It calls `sub_5F5ED0`. It tests `r0 >= 0`: when it holds, it tests
 * again; otherwise it sets the result to `0`. It returns an
 * `unsigned int`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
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
 * * The arrays.  The code adds a sign-extended index to a base and keeps
 *   a displacement in the access: the element of an array member, which
 *   GCC adds to its base in 64 bits, where a pointer plus an integer is
 *   summed on 32 bits and extended again (`clrldi`).
 *   `struct sub_5F8780_a0`, `struct sub_5F8780_a1` stand for what holds
 *   the array: GCC keeps the part of a member's offset that is a multiple
 *   of 16 with the index and the rest in the displacement, so the offsets
 *   are chosen to give the disc's split (docs/COMPILER.md, an element of
 *   an array member); the array's length, and the layout around it, are
 *   not known, and `[1]` is written.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5F8780_s0`, `struct sub_5F8780_s1`,
 *   `struct sub_5F8780_s2`, `struct sub_5F8780_s3` stand for what a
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
 * * The result.  A variable holds the value each side gives, and one
 *   `return` hands it on: on the disc, the sides' values meet before the
 *   return.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_5F8780` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5F8780_s0;
struct sub_5F8780_s1;
struct sub_5F8780_s2;
struct sub_5F8780_s3;
struct sub_5F8780_s0 {
    unsigned int f_0;
};
struct sub_5F8780_s1 {
    char pad_0[0x8];
    unsigned int f_8;
};
struct sub_5F8780_s2 {
    char pad_0[0x1C];
    char *f_1c;
};
struct sub_5F8780_s3 {
    char pad_0[0x8];
    struct sub_5F8780_s1 *f_8;
};

extern "C" {
extern int sub_5F5ED0(void *, int);
}

struct sub_5F8780_a0 {
    char f_0;
    char pad_1[0x3];
};

struct sub_5F8780_a1 {
    unsigned int f_0;
    char pad_4[0xC];
};

extern "C" unsigned int sub_5F8780(struct sub_5F8780_s3 *p0,
                                   int p1,
                                   unsigned int p2)
{
    int r0 = sub_5F5ED0(p0, p1);
    unsigned int rv0;
    if (r0 >= 0) {
        struct sub_5F8780_s1 *v0 = p0->f_8;
        struct sub_5F8780_s2 *v1 = *(struct sub_5F8780_s2 *const *)(&((struct
            sub_5F8780_a0 *)(v0->f_8))[r0]);
        char *v2 = v1->f_1c;
        struct sub_5F8780_s0 *q0 = (struct sub_5F8780_s0 *)(v2 - 0x4);
        if (v2 != 0 && q0->f_0 > p2) {
            rv0 = ((struct sub_5F8780_a1 *)v2)[p2].f_0;
        } else {
            rv0 = 0;
        }
    } else {
        rv0 = 0;
    }
    return rv0;
}
