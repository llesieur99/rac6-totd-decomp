/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_431A80`
 * Address  : 0x00431A80
 * Extent   : 0x00431A80 .. 0x00431B44 (196 bytes, 49 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F6D8`, at 0x0024F6D8 (disc)
 * Callee   : `sub_250A98`, at 0x00250A98 (disc)
 * Callee   : `sub_3B1C48`, at 0x003B1C48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 196 bytes at
 *            0x00431A80 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_431A80.cpp
 *     disc: match: 196 bytes at 0x431A80
 *
 * What the code does
 * ------------------
 * It calls `sub_3B1C48` and writes one field. It tests `q0->f_0 != 0`:
 * when it holds, it calls `sub_250A98` and writes one field. It tests
 * `q0->f_4 != 0`: when it holds, it calls `sub_250A98` and writes one
 * field. It writes one field. It tests `p0->f_131 != 0`: when it holds,
 * it calls `sub_24F6D8`.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24F6D8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_250A98` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).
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
 * * The arguments of `sub_24F6D8`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r10` is its own.
 * * The arguments of `sub_250A98`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7` is its own.
 * * The arguments of `sub_3B1C48`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r5`, `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_431A80_s0`, `struct sub_431A80_s1`,
 *   `struct sub_431A80_s2`, `struct sub_431A80_s3` stand for what a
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_431A80` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_431A80_s0;
struct sub_431A80_s1;
struct sub_431A80_s2;
struct sub_431A80_s3;
struct sub_431A80_s0 {
    char *f_0;
    char *f_4;
    unsigned char f_8;
};
struct sub_431A80_s1 {
    char pad_0[0x10];
    unsigned int f_10;
};
struct sub_431A80_s2 {
    char pad_0[0x54];
    struct sub_431A80_s1 *f_54;
};
struct sub_431A80_s3 {
    char pad_0[0x14];
    struct sub_431A80_s2 *f_14;
    char pad_18[0x119];
    unsigned char f_131;
};

extern "C" {
extern void sub_24F6D8(unsigned int, int);
extern void sub_250A98(void *, void *);
extern void sub_3B1C48(void *);
}

extern "C" void sub_431A80(struct sub_431A80_s3 *p0)
{
    struct sub_431A80_s2 *v0 = p0->f_14;
    struct sub_431A80_s1 *v1 = v0->f_54;
    v1->f_10 = (v1->f_10 | 2);
    sub_3B1C48(p0);
    struct sub_431A80_s0 *q0 = (struct sub_431A80_s0 *)((char *)p0 + 0x8);
    if (q0->f_0 != 0) {
        sub_250A98(q0, q0->f_0);
        q0->f_0 = 0;
    }
    if (q0->f_4 != 0) {
        sub_250A98(q0, q0->f_4);
        q0->f_4 = 0;
    }
    q0->f_8 = 0;
    if (p0->f_131 != 0) {
        sub_24F6D8((unsigned int)p0->f_14, 0);
    }
}
