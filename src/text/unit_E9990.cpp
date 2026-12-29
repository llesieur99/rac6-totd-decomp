/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_E99E0` calls `sub_E9990`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_E9990`
 * Address  : 0x000E9990
 * Extent   : 0x000E9990 .. 0x000E99B8 (40 bytes, 10 instructions)
 * Symbol   : `sub_E99E0`
 * Address  : 0x000E99E0
 * Extent   : 0x000E99E0 .. 0x000E9B00 (288 bytes, 72 instructions)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 328 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_E9990.cpp
 *     disc: match: 40 bytes at 0xE9990
 *     disc: match: 288 bytes at 0xE99E0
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
 * * `sub_E9990`.  It tests a condition: when it holds, it returns `1`;
 *   otherwise it returns `0`. It returns an `int`.
 * * `sub_E99E0`.  It calls `sub_E9990`. It tests `r0 == 0`: when it
 *   holds, it returns `0`; otherwise it calls a function through a
 *   pointer and `sub_BEE48`, tests again and returns `(unsigned char)r5`.
 *   It returns an `int`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (one of its two functions differs).
 * * The language.  The file is C++, as the game's own files are where
 *   these functions lie: classes and their destructors are found all
 *   around them, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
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

struct sub_E99E0_s0;
struct sub_E99E0_s1;
struct sub_E99E0_s2;
struct sub_E99E0_s3;
struct sub_E99E0_s4;
struct sub_E99E0_s5;
struct sub_E99E0_s6;
extern "C" {
int sub_E9990(char *p0);
int sub_E99E0(struct sub_E99E0_s6 *p0);
}

extern "C" int sub_E9990(char *p0)
{
    if (*(const unsigned int *)((char *)p0 + 0x14) == 3) {
        return 1;
    } else {
        return 0;
    }
}

struct sub_E99E0_s0 {
    char pad_0[0x3C];
    char *f_3c;
};
struct sub_E99E0_s1 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_E99E0_s2 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_E99E0_s3 {
    struct sub_E99E0_s0 *f_0;
};
struct sub_E99E0_s4 {
    struct sub_E99E0_s1 *f_0;
};
struct sub_E99E0_s5 {
    struct sub_E99E0_s2 *f_0;
};
struct sub_E99E0_s6 {
    char pad_0[0x10];
    struct sub_E99E0_s5 *f_10;
};

extern "C" {
extern unsigned char sub_BEE48(unsigned int, int, int);
}

extern "C" int sub_E99E0(struct sub_E99E0_s6 *p0)
{
    int r0 = sub_E9990((char *)p0);
    if (r0 == 0) {
        return 0;
    } else {
        struct sub_E99E0_s3 *v0 = (struct sub_E99E0_s3 *)p0->f_10;
        struct sub_E99E0_s0 *v1 = v0->f_0;
        char *v2 = v1->f_3c;
        unsigned char r1 = ((unsigned char (*)(void *))v2)(v0);
        if (r1 != 0) {
            struct sub_E99E0_s4 *v3 = (struct sub_E99E0_s4 *)p0->f_10;
            struct sub_E99E0_s1 *v4 = v3->f_0;
            char *v5 = v4->f_58;
            int r2 = ((int (*)(void *, int))v5)(v3, 0x15);
            unsigned char r3 = sub_BEE48((unsigned int)p0->f_10, (int)r2, 1);
            if (r3 != 0) {
                return 1;
            }
        }
        struct sub_E99E0_s5 *v6 = p0->f_10;
        struct sub_E99E0_s2 *v7 = v6->f_0;
        char *v8 = v7->f_58;
        int r4 = ((int (*)(void *, int))v8)(v6, 8);
        unsigned char r5 = sub_BEE48((unsigned int)p0->f_10, (int)r4, 1);
        return (unsigned char)r5;
    }
}
