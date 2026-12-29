/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1FDBD8`
 * Address  : 0x001FDBD8
 * Extent   : 0x001FDBD8 .. 0x001FDCC8 (240 bytes, 60 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11300`, at 0x00011300 (disc)
 * Callee   : `sub_13180`, at 0x00013180 (disc)
 * Callee   : `sub_1F2088`, at 0x001F2088 (disc)
 * Callee   : `sub_1FD728`, at 0x001FD728 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00895CF0 (disc), the first of the two TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 240 bytes at
 *            0x001FDBD8 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x00895CF0.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1FDBD8.cpp
 *     disc: match: 240 bytes at 0x1FDBD8, and its TOC entries at 0x895CF0
 *
 * What the code does
 * ------------------
 * It calls `sub_1FD728`. It tests `r0 != 0`: when it holds, it returns
 * `1`; otherwise it calls `sub_13180` and tests again. It returns an
 * `int`.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lfs f1,0x5DB8(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds a constant is the
 * constant itself, so the literal of the source is checked bit for bit.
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
 * * The arguments of `sub_11300`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r8` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_1FDBD8_s0` stands for what a pointer points to: only the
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
 * * The condition held first.  `t0` holds the tests an `if` joins as one
 *   `bool` before the `if` reads it; the compiler then lays out the code
 *   the tests reach as the disc does, and `a && b` written in the `if`
 *   gives other bytes (docs/COMPILER.md, a condition held in a variable).
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_1FDBD8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1FDBD8_s0;
struct sub_1FDBD8_s0 {
    char pad_0[0xC];
    float f_c;
    char pad_10[0x4];
    char *f_14;
};

extern "C" {
extern int sub_11300(void *);
extern unsigned char sub_13180(void *, int, float);
extern unsigned char sub_1F2088(unsigned int);
extern unsigned char sub_1FD728(void *);
}

extern "C" int sub_1FDBD8(struct sub_1FDBD8_s0 *p0)
{
    unsigned char r0 = sub_1FD728(p0);
    if (r0 != 0) {
        return 1;
    } else {
        char *v0 = p0->f_14;
        char *q0 = v0 + 0x2C;
        unsigned char r1 = sub_13180(q0, 0, -1.0f);
        if (r1 == 0) {
            return 0;
        } else {
            char *v1 = p0->f_14;
            char *q1 = v1 + 0x14C4;
            int r2 = sub_11300(q1);
            bool t0 = r2 != 0xB7 || p0->f_c > 0.25f;
            if (t0) {
                unsigned char r3 = sub_1F2088((unsigned int)p0->f_14);
                return (unsigned char)r3;
            } else {
                return 0;
            }
        }
    }
}
