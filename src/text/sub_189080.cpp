/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_189080`
 * Address  : 0x00189080
 * Extent   : 0x00189080 .. 0x00189130 (176 bytes, 44 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_12E10`, at 0x00012E10 (disc)
 * Callee   : `sub_BC1A0`, at 0x000BC1A0 (disc)
 * Callee   : `sub_BD0A8`, at 0x000BD0A8 (disc)
 * Callee   : `sub_C0790`, at 0x000C0790 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 176 bytes at
 *            0x00189080 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_189080.cpp
 *     disc: match: 176 bytes at 0x189080
 *
 * What the code does
 * ------------------
 * It calls `sub_12E10`. It tests `r0 == 0`: when it holds, it calls
 * `sub_C0790`; otherwise it calls `sub_12960` and `sub_BD0A8` and
 * `sub_BC1A0`.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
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
 * * The arguments of `sub_12960`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_12E10`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4` is its own.
 * * The arguments of `sub_C0790`.  The code hands it two, more than the
 *   one its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r4` before the call, and
 *   the compiler keeps no value nothing uses.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_189080_s0`, `struct sub_189080_s1` stand for what a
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_189080` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_189080_s0;
struct sub_189080_s1;
struct sub_189080_s0 {
    char pad_0[0x64];
    unsigned int f_64;
};
struct sub_189080_s1 {
    char pad_0[0x14];
    struct sub_189080_s0 *f_14;
};

extern "C" {
extern void sub_12960(void *, int);
extern unsigned char sub_12E10(unsigned int);
extern void sub_BC1A0(void *, void *);
extern void sub_BD0A8(void *, int);
extern void sub_C0790(void *, int);
}

extern "C" void sub_189080(struct sub_189080_s1 *p0)
{
    unsigned char r0 = sub_12E10((p0->f_14)->f_64);
    char *q0 = (char *)p0 + 0x8;
    if (r0 == 0) {
        sub_C0790(p0, 0x69);
    } else {
        sub_12960(q0, 0x69);
        char *q1 = (char *)p0 + 0x120;
        sub_BD0A8(q1, 0);
        sub_BC1A0(q1, p0->f_14);
    }
}
