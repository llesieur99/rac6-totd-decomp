/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_177C78` calls `sub_177B28`;
 * `sub_177C78` calls `sub_177BC0`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_177B28`
 * Address  : 0x00177B28
 * Extent   : 0x00177B28 .. 0x00177BC0 (152 bytes, 38 instructions)
 * Symbol   : `sub_177BC0`
 * Address  : 0x00177BC0
 * Extent   : 0x00177BC0 .. 0x00177C78 (184 bytes, 46 instructions)
 * Symbol   : `sub_177C78`
 * Address  : 0x00177C78
 * Extent   : 0x00177C78 .. 0x00177CC4 (76 bytes, 19 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 412 bytes of
 *            the three functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_177B28.cpp
 *     disc: match: 152 bytes at 0x177B28
 *     disc: match: 184 bytes at 0x177BC0
 *     disc: match: 76 bytes at 0x177C78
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
 * * `sub_177B28`.  It tests `p0->f_14 != 2`: when it holds, it returns
 *   `0`; otherwise it calls a function through a pointer and `sub_BEE48`
 *   and returns `(unsigned char)r1`. It returns an `int`.
 * * `sub_177BC0`.  It tests `q0 != 0`: when it holds, it calls
 *   `sub_11190` and tests again; otherwise it returns `0`. It returns an
 *   `int`.
 * * `sub_177C78`.  It calls `sub_177B28`. It tests `r0 == 0`: when it
 *   holds, it calls `sub_177BC0` and returns `(unsigned char)r1`;
 *   otherwise it returns `1`. It returns an `int`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (each of its functions differs).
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
 *   and uses.  A parameter `sub_177C78` hands unchanged to a routine of
 *   the file has the type of the routine's parameter: as an integer, the
 *   compiler would extend it at the call, which the disc does not do.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_177B28_s0;
struct sub_177B28_s1;
struct sub_177B28_s2;
struct sub_177BC0_s0;
struct sub_177BC0_s1;
struct sub_177BC0_s2;
extern "C" {
int sub_177B28(struct sub_177B28_s2 *p0);
int sub_177BC0(struct sub_177BC0_s2 *p0);
int sub_177C78(struct sub_177B28_s2 *p0);
}

struct sub_177B28_s0 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_177B28_s1 {
    struct sub_177B28_s0 *f_0;
};
struct sub_177B28_s2 {
    char pad_0[0x10];
    struct sub_177B28_s1 *f_10;
    unsigned int f_14;
};

extern "C" {
extern unsigned char sub_BEE48(void *, int, int);
}

extern "C" int sub_177B28(struct sub_177B28_s2 *p0)
{
    if (p0->f_14 != 2) {
        return 0;
    } else {
        int r0 = ((int (*)(void *, int))((p0->f_10)->f_0)->f_58)(p0->f_10, 8);
        unsigned char r1 = sub_BEE48(p0->f_10, (int)r0, 1);
        return (unsigned char)r1;
    }
}

struct sub_177BC0_s0 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_177BC0_s1 {
    struct sub_177BC0_s0 *f_0;
};
struct sub_177BC0_s2 {
    char pad_0[0x10];
    struct sub_177BC0_s1 *f_10;
};

extern "C" {
extern unsigned char sub_11190(void *);
extern unsigned char sub_BEE48(void *, int, int);
}

extern "C" int sub_177BC0(struct sub_177BC0_s2 *p0)
{
    char *q0 = (char *)p0->f_10 + 0x258;
    if (q0 != 0) {
        unsigned char r0 = sub_11190(q0);
        if (r0 == 0) {
            return 0;
        } else {
            int r1 =
                ((int (*)(void *, int))((p0->f_10)->f_0)->f_58)(p0->f_10, 0xF);
            unsigned char r2 = sub_BEE48(p0->f_10, (int)r1, 1);
            return (unsigned char)r2;
        }
    } else {
        return 0;
    }
}

extern "C" int sub_177C78(struct sub_177B28_s2 *p0)
{
    unsigned char r0 = sub_177B28(p0);
    if (r0 == 0) {
        unsigned char r1 = sub_177BC0((struct sub_177BC0_s2 *)p0);
        return (unsigned char)r1;
    } else {
        return 1;
    }
}
