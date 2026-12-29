/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with five tests: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_235538`
 * Address  : 0x00235538
 * Extent   : 0x00235538 .. 0x002355F8 (192 bytes, 48 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_233090`, at 0x00233090 (disc)
 * Callee   : `sub_2337D0`, at 0x002337D0 (disc)
 * Callee   : `sub_2338B0`, at 0x002338B0 (disc)
 * Callee   : `sub_233958`, at 0x00233958 (disc)
 * Callee   : `sub_233B78`, at 0x00233B78 (disc)
 * Callee   : `sub_233C80`, at 0x00233C80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 192 bytes at
 *            0x00235538 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_235538.cpp
 *     disc: match: 192 bytes at 0x235538
 *
 * What the code does
 * ------------------
 * It calls `sub_233B78`. It tests `r0 != 0`: when it holds, it returns
 * `1`; otherwise it calls `sub_2338B0` and tests again. It returns an
 * `int`.
 *
 * The extent
 * ----------
 * A frame and six calls.  The start is in the module descriptor; the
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_235538_s0` stands for what a pointer points to: only the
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_235538` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_235538_s0;
struct sub_235538_s0 {
    char pad_0[0x10];
    unsigned int f_10;
};

extern "C" {
extern unsigned char sub_233090(unsigned int);
extern unsigned char sub_2337D0(unsigned int);
extern unsigned char sub_2338B0(unsigned int);
extern unsigned char sub_233958(unsigned int);
extern unsigned char sub_233B78(unsigned int);
extern unsigned char sub_233C80(unsigned int);
}

extern "C" int sub_235538(struct sub_235538_s0 *p0)
{
    unsigned char r0 = sub_233B78(p0->f_10);
    if (r0 != 0) {
        return 1;
    } else {
        unsigned char r1 = sub_2338B0(p0->f_10);
        if (r1 == 0) {
            unsigned char r2 = sub_233958(p0->f_10);
            if (r2 == 0) {
                unsigned char r3 = sub_233090(p0->f_10);
                if (r3 == 0) {
                    unsigned char r4 = sub_2337D0(p0->f_10);
                    if (r4 == 0) {
                        unsigned char r5 = sub_233C80(p0->f_10);
                        return (unsigned char)r5;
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
