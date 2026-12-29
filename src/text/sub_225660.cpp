/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 15 tests: it calls 16 functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_225660`
 * Address  : 0x00225660
 * Extent   : 0x00225660 .. 0x00225818 (440 bytes, 110 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_1F1330`, at 0x001F1330 (disc)
 * Callee   : `sub_1F1508`, at 0x001F1508 (disc)
 * Callee   : `sub_1F1908`, at 0x001F1908 (disc)
 * Callee   : `sub_1F19F8`, at 0x001F19F8 (disc)
 * Callee   : `sub_1F1CC0`, at 0x001F1CC0 (disc)
 * Callee   : `sub_1F1E30`, at 0x001F1E30 (disc)
 * Callee   : `sub_1F1FA8`, at 0x001F1FA8 (disc)
 * Callee   : `sub_1F2360`, at 0x001F2360 (disc)
 * Callee   : `sub_1F2640`, at 0x001F2640 (disc)
 * Callee   : `sub_1F28B0`, at 0x001F28B0 (disc)
 * Callee   : `sub_1F2AE8`, at 0x001F2AE8 (disc)
 * Callee   : `sub_1F2D98`, at 0x001F2D98 (disc)
 * Callee   : `sub_1F2FA8`, at 0x001F2FA8 (disc)
 * Callee   : `sub_1F3728`, at 0x001F3728 (disc)
 * Callee   : `sub_1F3C78`, at 0x001F3C78 (disc)
 * Callee   : `sub_1F5240`, at 0x001F5240 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 440 bytes at
 *            0x00225660 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_225660.cpp
 *     disc: match: 440 bytes at 0x225660
 *
 * What the code does
 * ------------------
 * It calls `sub_1F1908`. It tests `r0 != 0`: when it holds, it returns
 * `1`; otherwise it calls `sub_1F2FA8` and tests again. It returns an
 * `int`.
 *
 * The extent
 * ----------
 * A frame and 16 calls.  The start is in the module descriptor; the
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
 * * The arguments of `sub_1F1330`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
 * * The arguments of `sub_1F19F8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_1F1FA8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4` is its own.
 * * The arguments of `sub_1F2360`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8` is its own.
 * * The arguments of `sub_1F2640`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r10` is its own.
 * * The arguments of `sub_1F2AE8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4` is its own.
 * * The arguments of `sub_1F2D98`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The arguments of `sub_1F3728`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7` is its own.
 * * The arguments of `sub_1F3C78`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
 * * The arguments of `sub_1F5240`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_225660_s0` stands for what a pointer points to: only the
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
 * * The name.  `sub_225660` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_225660_s0;
struct sub_225660_s0 {
    char pad_0[0x14];
    unsigned int f_14;
};

extern "C" {
extern unsigned char sub_1F1330(unsigned int);
extern unsigned char sub_1F1508(unsigned int);
extern unsigned char sub_1F1908(unsigned int);
extern unsigned char sub_1F19F8(unsigned int);
extern unsigned char sub_1F1CC0(unsigned int);
extern unsigned char sub_1F1E30(unsigned int, int);
extern unsigned char sub_1F1FA8(unsigned int);
extern unsigned char sub_1F2360(unsigned int);
extern unsigned char sub_1F2640(unsigned int);
extern unsigned char sub_1F28B0(unsigned int);
extern unsigned char sub_1F2AE8(unsigned int);
extern unsigned char sub_1F2D98(unsigned int);
extern unsigned char sub_1F2FA8(unsigned int);
extern unsigned char sub_1F3728(unsigned int, int);
extern unsigned char sub_1F3C78(unsigned int);
extern unsigned char sub_1F5240(unsigned int);
}

extern "C" int sub_225660(struct sub_225660_s0 *p0)
{
    unsigned char r0 = sub_1F1908(p0->f_14);
    if (r0 != 0) {
        return 1;
    } else {
        unsigned char r1 = sub_1F2FA8(p0->f_14);
        if (r1 == 0) {
            unsigned char r2 = sub_1F2AE8(p0->f_14);
            if (r2 == 0) {
                unsigned char r3 = sub_1F3C78(p0->f_14);
                if (r3 == 0) {
                    unsigned char r4 = sub_1F2D98(p0->f_14);
                    if (r4 == 0) {
                        unsigned char r5 = sub_1F3728(p0->f_14, 0);
                        if (r5 == 0) {
                            unsigned char r6 = sub_1F2360(p0->f_14);
                            if (r6 == 0) {
                                unsigned char r7 = sub_1F19F8(p0->f_14);
                                if (r7 == 0) {
                                    unsigned char r8 = sub_1F2640(p0->f_14);
                                    if (r8 == 0) {
                                        unsigned char r9 =
                                            sub_1F28B0(p0->f_14);
                                        if (r9 == 0) {
                                            unsigned char r10 =
                                                sub_1F1508(p0->f_14);
                                            if (r10 == 0) {
                                                unsigned char r11 =
                                                    sub_1F1CC0(p0->f_14);
                                                if (r11 == 0) {
                                                    unsigned char r12 =
                                                        sub_1F1E30(p0->f_14,
                                                                   0);
                                                    if (r12 == 0) {
                                                        unsigned char r13 =
                                                            sub_1F1FA8(
                                                            p0->f_14);
                                                        if (r13 == 0) {
                                                            unsigned char r14
                                                                = sub_1F1330(
                                                                p0->f_14);
                                                            if (r14 == 0) {
                                                                unsigned char
                                                                    r15 =
                                                                    sub_1F5240(
                                                                    p0->f_14);
                                                                return (
                                                                    unsigned
                                                                    char)r15;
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
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    }
}
