/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_67960`
 * Address  : 0x00067960
 * Extent   : 0x00067960 .. 0x00067A58 (248 bytes, 62 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_10770`, at 0x00010770 (disc)
 * Callee   : `sub_12980`, at 0x00012980 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 248 bytes at
 *            0x00067960 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_67960.cpp
 *     disc: match: 248 bytes at 0x67960
 *
 * What the code does
 * ------------------
 * It tests `v0->f_50 != 0xFFFF`: when it holds, it calls `sub_10770` and
 * `sub_12980`. It tests `p0->f_13b != 0`: when it holds, it calls
 * `sub_10350` and tests again.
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
 * * The arguments of `sub_10350`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7` is its own.
 * * The arguments of `sub_10770`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_67960_s0`, `struct sub_67960_s1`, `struct sub_67960_s2`,
 *   `struct sub_67960_s3`, `struct sub_67960_s4` stand for what a pointer
 *   points to: only the fields the code reaches are written, at their
 *   offsets, named by them, with padding between them; the rest of the
 *   layout is unknown.  The code reaches the fields through the structure
 *   because the compiler then keeps each field's offset in the load or
 *   store that uses it, as the disc does; a byte pointer plus an offset
 *   makes it compute the address apart when the code reaches the same
 *   field twice.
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
 * * The name.  `sub_67960` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_67960_s0;
struct sub_67960_s1;
struct sub_67960_s2;
struct sub_67960_s3;
struct sub_67960_s4;
struct sub_67960_s0 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_67960_s1 {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[0x2];
    struct sub_67960_s3 *f_54;
    char pad_58[0x28];
    unsigned int f_80;
    unsigned int f_84;
    unsigned int f_88;
    char pad_8c[0xC];
    unsigned int f_98;
    char pad_9c[0x34];
    float f_d0;
};
struct sub_67960_s2 {
    char pad_0[0x80];
    struct sub_67960_s0 *f_80;
};
struct sub_67960_s3 {
    char pad_0[0x48];
    unsigned int f_48;
    unsigned int f_4c;
};
struct sub_67960_s4 {
    char pad_0[0x14];
    struct sub_67960_s2 *f_14;
    char pad_18[0x123];
    unsigned char f_13b;
};

extern "C" {
extern void sub_10350(void *, int);
extern void sub_10770(unsigned int, unsigned int, unsigned int);
extern void sub_12980(unsigned int,
                      unsigned int,
                      unsigned int,
                      unsigned int,
                      void *,
                      void *,
                      float,
                      unsigned int);
}

extern "C" void sub_67960(struct sub_67960_s4 *p0)
{
    struct sub_67960_s1 *v0 = (struct sub_67960_s1 *)p0->f_14;
    if (v0->f_50 != 0xFFFF) {
        sub_10770(v0->f_80, v0->f_84, v0->f_88);
        struct sub_67960_s3 *v1 = v0->f_54;
        char *q0 = (char *)v0 + 0x30;
        sub_12980(v0->f_80,
                  v1->f_48,
                  v0->f_88,
                  v1->f_4c,
                  v0,
                  q0,
                  v0->f_d0,
                  v0->f_98);
    }
    if (p0->f_13b != 0) {
        struct sub_67960_s2 *v2 = p0->f_14;
        struct sub_67960_s0 *v3 = v2->f_80;
        sub_10350(v3, 0);
        if (v3 != 0) {
            v3->f_79 = (v3->f_79 & 0xFFFFFFF7);
        }
    }
}
