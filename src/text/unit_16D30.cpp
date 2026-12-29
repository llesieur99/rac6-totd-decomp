/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_16E38` calls `sub_16D30`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_16D30`
 * Address  : 0x00016D30
 * Extent   : 0x00016D30 .. 0x00016D74 (68 bytes, 17 instructions)
 * Symbol   : `sub_16E38`
 * Address  : 0x00016E38
 * Extent   : 0x00016E38 .. 0x00016FC0 (392 bytes, 98 instructions)
 * Callee   : `sub_14A48`, at 0x00014A48 (disc)
 * Callee   : `sub_14C48`, at 0x00014C48 (disc)
 * Callee   : `sub_15EF8`, at 0x00015EF8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 460 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_16D30.cpp
 *     disc: match: 68 bytes at 0x16D30
 *     disc: match: 392 bytes at 0x16E38
 *
 * The file
 * --------
 * The call has no `nop` after it, and a call last in a function is a
 * jump: the compiler knew that the callee binds locally, which it does
 * for a function defined in the same file, and then never leaves the
 * linker a TOC to restore.  So the functions are written in one file, in
 * the order of their addresses, each routine declared before the first
 * function that calls it; `-ffunction-sections` puts each in a section of
 * its own, which the gate links at its address.  With the routine
 * declared apart, in a file of its own, the call is followed by a `nop`,
 * and the function is longer.
 *
 * What the code does
 * ------------------
 * * `sub_16D30`.  It calls `sub_14A48` and returns `(r0 != -1)`. It
 *   returns an `int`.
 * * `sub_16E38`.  It calls `sub_15EF8`. It tests `r0 == 0`: when it
 *   holds, it calls a function through a pointer and `sub_14C48` and
 *   tests again. It tests `p0->f_40 > 2`: when it holds, it calls
 *   `sub_16D30` and a function through a pointer and `sub_14C48`, tests
 *   again and returns `(unsigned char)r2`; otherwise it returns `0`. It
 *   returns an `int`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (both its functions differ).
 * * The language.  The file is C++, as the game's own files are where
 *   these functions lie (docs/COMPILER.md, the language of the game's
 *   files), and the code agrees: the condition of a C++ `if` is a `bool`,
 *   and the compiler lays the tests out as the disc has them; the same
 *   `if` in C gives other bytes.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime; it is not measured on the code.
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_16D30_s0;
struct sub_16E38_s0;
struct sub_16E38_s1;
struct sub_16E38_s2;
struct sub_16E38_s3;
struct sub_16E38_s4;
struct sub_16E38_s5;
struct sub_16E38_s6;
extern "C" {
int sub_16D30(struct sub_16D30_s0 *p0);
int sub_16E38(struct sub_16E38_s6 *p0);
}

struct sub_16D30_s0 {
    char pad_0[0x10];
    unsigned int f_10;
};

extern "C" {
extern int sub_14A48(unsigned int, int);
}

extern "C" int sub_16D30(struct sub_16D30_s0 *p0)
{
    int r0 = sub_14A48(p0->f_10, 0xA);
    return (r0 != -1);
}

struct sub_16E38_s0 {
    char pad_0[0x4C];
    char *f_4c;
};
struct sub_16E38_s1 {
    char pad_0[0x4C];
    char *f_4c;
};
struct sub_16E38_s2 {
    char pad_0[0x4C];
    char *f_4c;
};
struct sub_16E38_s3 {
    struct sub_16E38_s0 *f_0;
};
struct sub_16E38_s4 {
    struct sub_16E38_s1 *f_0;
};
struct sub_16E38_s5 {
    struct sub_16E38_s2 *f_0;
};
struct sub_16E38_s6 {
    char pad_0[0x10];
    struct sub_16E38_s4 *f_10;
    char pad_14[0x2C];
    unsigned char f_40;
    unsigned char f_41;
};

extern "C" {
extern unsigned char sub_14C48(unsigned int, int, int);
extern unsigned char sub_15EF8(void *);
}

extern "C" int sub_16E38(struct sub_16E38_s6 *p0)
{
    char *v0 = (char *)p0->f_10;
    char *q0 = v0 + 0x70;
    unsigned char r0 = sub_15EF8(q0);
    if (r0 == 0) {
        struct sub_16E38_s4 *v1 = p0->f_10;
        struct sub_16E38_s1 *v2 = v1->f_0;
        char *v3 = v2->f_4c;
        int r6 = ((int (*)(void *, int))v3)(v1, 1);
        unsigned char r7 = sub_14C48((unsigned int)p0->f_10, (int)r6, 1);
        if (r7 != 0) {
            return 1;
        }
    }
    if (p0->f_40 > 2) {
        if (p0->f_41 != 0
                && (unsigned char)sub_16D30((struct sub_16D30_s0 *)p0) != 0) {
            struct sub_16E38_s5 *v4 = (struct sub_16E38_s5 *)p0->f_10;
            struct sub_16E38_s2 *v5 = v4->f_0;
            char *v6 = v5->f_4c;
            int r4 = ((int (*)(void *, int))v6)(v4, 8);
            unsigned char r5 = sub_14C48((unsigned int)p0->f_10, (int)r4, 1);
            if (r5 != 0) {
                return 1;
            }
        }
        struct sub_16E38_s3 *v7 = (struct sub_16E38_s3 *)p0->f_10;
        struct sub_16E38_s0 *v8 = v7->f_0;
        char *v9 = v8->f_4c;
        int r1 = ((int (*)(void *, int))v9)(v7, 5);
        unsigned char r2 = sub_14C48((unsigned int)p0->f_10, (int)r1, 1);
        return (unsigned char)r2;
    } else {
        return 0;
    }
}
