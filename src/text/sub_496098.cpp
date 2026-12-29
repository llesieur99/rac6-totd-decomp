/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_48F528`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_496098`
 * Address  : 0x00496098
 * Extent   : 0x00496098 .. 0x00496100 (104 bytes, 26 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_48F528`, at 0x0048F528 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 104 bytes at
 *            0x00496098 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_496098.cpp
 *     disc: match: 104 bytes at 0x496098
 *
 * What the code does
 * ------------------
 * It calls `sub_48F528`.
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
 * * The arguments of `sub_48F528`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r7`, `r8`, `r9`, `r10` is its own.
 * * The arrays.  The code adds a sign-extended index to a base and keeps
 *   a displacement in the access: the element of an array member, which
 *   GCC adds to its base in 64 bits, where a pointer plus an integer is
 *   summed on 32 bits and extended again (`clrldi`).
 *   `struct sub_496098_a0`, `struct sub_496098_a1`,
 *   `struct sub_496098_a2`, `struct sub_496098_a3` stand for what holds
 *   the array: GCC keeps the part of a member's offset that is a multiple
 *   of 16 with the index and the rest in the displacement, so the offsets
 *   are chosen to give the disc's split (docs/COMPILER.md, an element of
 *   an array member); the array's length, and the layout around it, are
 *   not known, and `[1]` is written.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_496098_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_496098` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_496098_a0 {
    char *f_0;
    char pad_4[0x8];
};
struct sub_496098_a1 {
    char pad_0[0x10];
    struct sub_496098_a0 a[1];
};
struct sub_496098_a2 {
    unsigned int f_0;
    char pad_4[0x8];
};
struct sub_496098_a3 {
    char pad_0[0x10];
    struct sub_496098_a2 a[1];
};

struct sub_496098_s0;
struct sub_496098_s0 {
    char pad_0[0x94];
    char *f_94;
};

extern "C" {
extern void sub_48F528(unsigned int, void *);
}

extern "C" void sub_496098(char *p0, int p1, int p2, struct sub_496098_s0 *p3)
{
    char *v0 = p3->f_94;
    char *v1 = ((struct sub_496098_a1 *)v0)->a[(p2 & 0xFFFF) + 212].f_0;
    char *q0 = v1 + 0x24;
    sub_48F528(((struct sub_496098_a3 *)p0)->a[(p1 & 0xFFFF) + 212].f_0, q0);
}
