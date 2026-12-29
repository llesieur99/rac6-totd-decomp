/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with nine tests: it calls seven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1F4F30`
 * Address  : 0x001F4F30
 * Extent   : 0x001F4F30 .. 0x001F5080 (336 bytes, 84 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10550`, at 0x00010550 (disc)
 * Callee   : `sub_113F0`, at 0x000113F0 (disc)
 * Callee   : `sub_12870`, at 0x00012870 (disc)
 * Callee   : `sub_13390`, at 0x00013390 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_1D7580`, at 0x001D7580 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 336 bytes at
 *            0x001F4F30 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1F4F30.cpp
 *     disc: match: 336 bytes at 0x1F4F30
 *
 * What the code does
 * ------------------
 * It calls `sub_10550` and `sub_113F0`. It tests
 * `(r1 - 0x92) > 1 && r1 != 0x393`: when it holds, it calls `sub_13390`
 * and tests again; otherwise it returns `0`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and seven calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).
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
 * * The arguments of `sub_12870`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7` is its own.
 * * The arguments of `sub_1D7580`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_1F4F30_s0`, `struct sub_1F4F30_s1`,
 *   `struct sub_1F4F30_s2`, `struct sub_1F4F30_s3`,
 *   `struct sub_1F4F30_s4` stand for what a pointer points to: only the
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
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_1F4F30` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1F4F30_s0;
struct sub_1F4F30_s1;
struct sub_1F4F30_s2;
struct sub_1F4F30_s3;
struct sub_1F4F30_s4;
struct sub_1F4F30_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_1F4F30_s1 {
    char pad_0[0x40];
    struct sub_1F4F30_s2 *f_40;
};
struct sub_1F4F30_s2 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_1F4F30_s3 {
    char pad_0[0x7C];
    char *f_7c;
};
struct sub_1F4F30_s4 {
    struct sub_1F4F30_s3 *f_0;
};

extern "C" {
extern char *sub_10550(void *);
extern unsigned int sub_113F0(void *);
extern char *sub_12870(unsigned int);
extern char *sub_13390(void *);
extern unsigned char sub_13C10(void *, int);
extern unsigned char sub_1D7580(unsigned int);
}

extern "C" int sub_1F4F30(struct sub_1F4F30_s4 *p0)
{
    int x1;
    char *q0 = (char *)p0 + 0x14B0;
    char *r0 = sub_10550(q0);
    unsigned int r1 = sub_113F0(r0);
    if ((r1 - 0x92) > 1 && r1 != 0x393) {
        char *q1 = (char *)p0 + 0x1E00;
        struct sub_1F4F30_s0 *r2 = (struct sub_1F4F30_s0 *)(sub_13390(q1));
        if (r2 != 0) {
            if (r2->f_40 != 0) {
                unsigned char r3 = sub_13C10(r2->f_40, 0x161);
                if (r3 == 0) {
                    return 0;
                } else {
                    unsigned int v0 = (unsigned int)r2->f_40;
                    unsigned char r4 = sub_1D7580(v0);
                    if (r4 != 0) {
                        struct sub_1F4F30_s1 *r5 =
                            (struct sub_1F4F30_s1 *)(sub_12870(v0));
                        if (r5 != 0) {
                            struct sub_1F4F30_s2 *v1 = r5->f_40;
                            if (v1->f_4 != 0x1D5) {
                                if (v1->f_4 != 0x394) {
                                    if (v1->f_4 == 0x174) {
                                        struct sub_1F4F30_s3 *v2 = p0->f_0;
                                        x1 = 0x92;
                                        unsigned char r6 = ((unsigned char (*)(
                                            void *, int))v2->f_7c)(p0, x1);
                                        return (unsigned char)r6;
                                    } else {
                                        return 0;
                                    }
                                } else {
                                    x1 = 0x393;
                                    unsigned char r6 = ((unsigned char (*)(
                                        void *, int))(p0->f_0)->f_7c)(p0, x1);
                                    return (unsigned char)r6;
                                }
                            } else {
                                x1 = 0x93;
                                unsigned char r6 = ((unsigned char (*)(void *,
                                    int))(p0->f_0)->f_7c)(p0, x1);
                                return (unsigned char)r6;
                            }
                        } else {
                            return 0;
                        }
                    } else {
                        return 0;
                    }
                }
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
