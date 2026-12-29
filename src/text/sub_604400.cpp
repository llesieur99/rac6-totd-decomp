/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_604400`
 * Address  : 0x00604400
 * Extent   : 0x00604400 .. 0x006044C8 (200 bytes, 50 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5FD378`, at 0x005FD378 (disc)
 * Callee   : `sub_602C90`, at 0x00602C90 (disc)
 * Callee   : `sub_605040`, at 0x00605040 (disc)
 * Callee   : `sub_6051C8`, at 0x006051C8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 200 bytes at
 *            0x00604400 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_604400.cpp
 *     disc: match: 200 bytes at 0x604400
 *
 * What the code does
 * ------------------
 * It calls `sub_602C90` and `sub_605040`. It tests `r1 == 0`: when it
 * holds, it calls `sub_6051C8`. It calls `sub_605040`. It tests
 * `r2 != 0`: when it holds, it calls `sub_5FD378` and returns `q0`;
 * otherwise it calls `sub_602C90` and returns `q1`. It returns a
 * `char *`.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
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
 * * The arguments of `sub_602C90`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_604400_s0`, `struct sub_604400_s1` stand for what a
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
 * * The name.  `sub_604400` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_604400_s0;
struct sub_604400_s1;
struct sub_604400_s0 {
    char pad_0[0x170];
    char *f_170;
};
struct sub_604400_s1 {
    char pad_0[0x100];
    unsigned int f_100;
    char pad_104[0x3F];
    unsigned char f_143;
};

extern "C" {
extern char *sub_5FD378(void *, unsigned char);
extern char *sub_602C90(unsigned int);
extern char *sub_605040(void *);
extern void sub_6051C8(void *);
}

extern "C" char *sub_604400(struct sub_604400_s1 *p0)
{
    char *r0 = sub_602C90(p0->f_100);
    char *r1 = sub_605040(r0);
    if (r1 == 0) {
        sub_6051C8(r0);
    }
    char *r2 = sub_605040(r0);
    if (r2 != 0) {
        char *r3 = sub_5FD378(r2, p0->f_143);
        char *q0 = r3 + 0x40;
        return q0;
    } else {
        struct sub_604400_s0 *r4 =
            (struct sub_604400_s0 *)(sub_602C90(p0->f_100));
        char *v0 = r4->f_170;
        char *q1 = v0 + 0x30;
        return q1;
    }
}
