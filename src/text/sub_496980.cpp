/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_496980`
 * Address  : 0x00496980
 * Extent   : 0x00496980 .. 0x00496A78 (248 bytes, 62 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_48F488`, at 0x0048F488 (disc)
 * Callee   : `sub_48F4B0`, at 0x0048F4B0 (disc)
 * Callee   : `sub_48F4C0`, at 0x0048F4C0 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A6B30 (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 248 bytes at
 *            0x00496980 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A6B30.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_496980.cpp
 *     disc: match: 248 bytes at 0x496980, and its TOC entries at 0x8A6B30
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it tests again; otherwise it sets
 * the result to `0x2FFFF`. It returns a `char *`.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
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
 * `lfs f1,0x6C10(r2)`.  The base is the module descriptor's for this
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
 * * The arrays.  The code adds a sign-extended index to a base and keeps
 *   a displacement in the access: the element of an array member, which
 *   GCC adds to its base in 64 bits, where a pointer plus an integer is
 *   summed on 32 bits and extended again (`clrldi`).
 *   `struct sub_496980_a0`, `struct sub_496980_a1`,
 *   `struct sub_496980_a2` stand for what holds the array: GCC keeps the
 *   part of a member's offset that is a multiple of 16 with the index and
 *   the rest in the displacement, so the offsets are chosen to give the
 *   disc's split (docs/COMPILER.md, an element of an array member); the
 *   array's length, and the layout around it, are not known, and `[1]` is
 *   written.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_496980_s0`, `struct sub_496980_s1`,
 *   `struct sub_496980_s2`, `struct sub_496980_s3`,
 *   `struct sub_496980_s4` stand for what a pointer points to: only the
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
 * * The result.  A variable holds the value each side gives, and one
 *   `return` hands it on: on the disc, the sides' values meet before the
 *   return.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_496980` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_496980_a0 {
    unsigned int a[1];
};
struct sub_496980_a1 {
    struct sub_496980_s1 *f_0;
    char pad_4[0x8];
};
struct sub_496980_a2 {
    char pad_0[0x10];
    struct sub_496980_a1 a[1];
};

struct sub_496980_s0;
struct sub_496980_s1;
struct sub_496980_s2;
struct sub_496980_s3;
struct sub_496980_s4;
struct sub_496980_s0 {
    struct sub_496980_s3 *f_0;
};
struct sub_496980_s1 {
    char pad_0[0x18];
    unsigned int f_18;
    unsigned int f_1c;
};
struct sub_496980_s2 {
    char pad_0[0x1C];
    struct sub_496980_s4 *f_1c;
};
struct sub_496980_s3 {
    char pad_0[0x1C];
    unsigned int f_1c;
};
struct sub_496980_s4 {
    char pad_0[0x18];
    unsigned int f_18;
};

extern "C" {
extern void sub_48F488(void *, float);
extern void sub_48F4B0(void *, int);
extern char *sub_48F4C0(void *);
}

extern "C" char *sub_496980(char *p0, int p1)
{
    char *rv0;
    if (((struct sub_496980_a0 *)p0)->a[p1] != 0x2FFFF) {
        struct sub_496980_s0 *q0 = (struct sub_496980_s0 *)(p0 + 0xB90);
        struct sub_496980_s1 *v0 = ((struct sub_496980_a2 *)p0)->a[(((struct
            sub_496980_a0 *)p0)->a[p1] & 0xFFFF) + 212].f_0;
        if (v0 != 0) {
            struct sub_496980_s2 *v1 = (struct sub_496980_s2 *)q0->f_0;
            if (v1 != 0) {
                struct sub_496980_s4 *v2 = v1->f_1c;
                v2->f_18 = (unsigned int)v0;
                v0->f_18 = (unsigned int)q0->f_0;
                v0->f_1c = (unsigned int)v2;
                struct sub_496980_s3 *v3 = q0->f_0;
                v3->f_1c = (unsigned int)v0;
            } else {
                q0->f_0 = (struct sub_496980_s3 *)v0;
                v0->f_18 = (unsigned int)v0;
                v0->f_1c = (unsigned int)v0;
            }
            sub_48F488(v0, 0.0f);
            sub_48F4B0(v0, 0x11);
            char *r2 = sub_48F4C0(v0);
            rv0 = r2;
        } else {
            rv0 = (char *)0x2FFFF;
        }
    } else {
        rv0 = (char *)0x2FFFF;
    }
    return rv0;
}
