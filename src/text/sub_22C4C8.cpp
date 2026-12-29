/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with nine tests: it calls eleven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_22C4C8`
 * Address  : 0x0022C4C8
 * Extent   : 0x0022C4C8 .. 0x0022C648 (384 bytes, 96 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_1F1330`, at 0x001F1330 (disc)
 * Callee   : `sub_1F1508`, at 0x001F1508 (disc)
 * Callee   : `sub_1F15F0`, at 0x001F15F0 (disc)
 * Callee   : `sub_1F19F8`, at 0x001F19F8 (disc)
 * Callee   : `sub_1F1CC0`, at 0x001F1CC0 (disc)
 * Callee   : `sub_1F1E30`, at 0x001F1E30 (disc)
 * Callee   : `sub_1F1FA8`, at 0x001F1FA8 (disc)
 * Callee   : `sub_1F2360`, at 0x001F2360 (disc)
 * Callee   : `sub_1F3728`, at 0x001F3728 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00897168 (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 384 bytes at
 *            0x0022C4C8 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x00897168.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_22C4C8.cpp
 *     disc: match: 384 bytes at 0x22C4C8, and its TOC entries at 0x897168
 *
 * What the code does
 * ------------------
 * It calls `sub_12B60`. It tests `!(r0 >= 11.0f)`: when it holds, it
 * returns `0`; otherwise it calls `sub_11330` and `sub_1F15F0` and
 * `sub_1F3728` and tests again. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and eleven calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lfs f0,0x7230(r2)`.  The base is the module descriptor's for this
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
 *   this function lies (docs/COMPILER.md, the language of the game's
 *   files), and the code agrees: the condition of a C++ `if` is a `bool`,
 *   and the compiler lays the tests out as the disc has them; the same
 *   `if` in C gives other bytes.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The arguments of `sub_12B60`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_1F1508`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The arguments of `sub_1F19F8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
 * * The arguments of `sub_1F1CC0`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7` is its own.
 * * The arguments of `sub_1F1E30`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8` is its own.
 * * The arguments of `sub_1F1FA8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r10` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_22C4C8_s0`, `struct sub_22C4C8_s1` stand for what a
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
 * * The tests in one condition.  An `if` joins the tests with `&&`: the
 *   side that returns falls through with a copy of the epilogue of its
 *   own, as on the disc.  C lays out the same `if`, or the tests as two
 *   `if`s, otherwise (docs/COMPILER.md, a test and a call as one truth
 *   value).
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_22C4C8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_22C4C8_s0;
struct sub_22C4C8_s1;
struct sub_22C4C8_s0 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_22C4C8_s1 {
    char pad_0[0x14];
    struct sub_22C4C8_s0 *f_14;
};

extern "C" {
extern unsigned char sub_11330(unsigned int);
extern float sub_12B60(unsigned int);
extern unsigned char sub_1F1330(unsigned int);
extern unsigned char sub_1F1508(unsigned int);
extern unsigned char sub_1F15F0(unsigned int, int);
extern unsigned char sub_1F19F8(unsigned int);
extern unsigned char sub_1F1CC0(unsigned int);
extern unsigned char sub_1F1E30(unsigned int, int);
extern unsigned char sub_1F1FA8(unsigned int);
extern unsigned char sub_1F2360(unsigned int);
extern unsigned char sub_1F3728(unsigned int, int);
}

extern "C" int sub_22C4C8(struct sub_22C4C8_s1 *p0)
{
    struct sub_22C4C8_s0 *v0 = p0->f_14;
    unsigned int v1 = v0->f_14;
    float r0 = sub_12B60(v1);
    if (!(r0 >= 11.0f)) {
        return 0;
    } else {
        unsigned char r1 = sub_11330(v1);
        if (r1 != 0 && sub_1F15F0((unsigned int)p0->f_14, 0) != 0) {
            return 1;
        }
        unsigned char r3 = sub_1F3728((unsigned int)p0->f_14, 0);
        if (r3 != 0) {
            return 1;
        } else {
            unsigned char r4 = sub_1F2360((unsigned int)p0->f_14);
            if (r4 == 0) {
                unsigned char r5 = sub_1F19F8((unsigned int)p0->f_14);
                if (r5 == 0) {
                    unsigned char r6 = sub_1F1508((unsigned int)p0->f_14);
                    if (r6 == 0) {
                        unsigned char r7 = sub_1F1CC0((unsigned int)p0->f_14);
                        if (r7 == 0) {
                            unsigned char r8 =
                                sub_1F1E30((unsigned int)p0->f_14, 0);
                            if (r8 == 0) {
                                unsigned char r9 =
                                    sub_1F1FA8((unsigned int)p0->f_14);
                                if (r9 == 0) {
                                    unsigned char r10 =
                                        sub_1F1330((unsigned int)p0->f_14);
                                    return (unsigned char)r10;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        return 1;
                    }
                } else {
                    return 1;
                }
            } else {
                return 1;
            }
        }
    }
}
