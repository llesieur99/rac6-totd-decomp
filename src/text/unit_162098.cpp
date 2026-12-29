/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Four functions of one source file: `sub_162700` calls `sub_162098`;
 * `sub_162700` calls `sub_162590`; `sub_162700` calls `sub_162648`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_162098`
 * Address  : 0x00162098
 * Extent   : 0x00162098 .. 0x00162150 (184 bytes, 46 instructions)
 * Symbol   : `sub_162590`
 * Address  : 0x00162590
 * Extent   : 0x00162590 .. 0x00162648 (184 bytes, 46 instructions)
 * Symbol   : `sub_162648`
 * Address  : 0x00162648
 * Extent   : 0x00162648 .. 0x00162700 (184 bytes, 46 instructions)
 * Symbol   : `sub_162700`
 * Address  : 0x00162700
 * Extent   : 0x00162700 .. 0x00162798 (152 bytes, 38 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 704 bytes of
 *            the four functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_162098.cpp
 *     disc: match: 184 bytes at 0x162098
 *     disc: match: 184 bytes at 0x162590
 *     disc: match: 184 bytes at 0x162648
 *     disc: match: 152 bytes at 0x162700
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
 * * `sub_162098`.  It calls `sub_11190`. It tests several conditions as
 *   one: when it holds, it returns `0`. It calls a function through a
 *   pointer and `sub_BEE48`. It returns an `int`.
 * * `sub_162590`.  It tests `q0 != 0`: when it holds, it calls
 *   `sub_11190` and tests again; otherwise it returns `0`. It returns an
 *   `int`.
 * * `sub_162648`.  It tests `q0 != 0`: when it holds, it calls
 *   `sub_11190` and tests again; otherwise it returns `0`. It returns an
 *   `int`.
 * * `sub_162700`.  It tests `*(const unsigned int *)(p0 + 0x14) != 2`:
 *   when it holds, it returns `0`. It calls `sub_162098`. It tests
 *   `r0 == 0`: when it holds, it calls `sub_162648` and tests again. It
 *   returns an `int`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (each of its functions differs).
 * * The language.  The file is C++, as the game's own files are where
 *   these functions lie (docs/COMPILER.md, the language of the game's
 *   files), and the code agrees: the condition of a C++ `if` is a `bool`,
 *   and the compiler lays the tests out as the disc has them; the same
 *   `if` in C gives other bytes.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime; it is not measured on the code.
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (one of its four functions differs).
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

struct sub_162098_s0;
struct sub_162098_s1;
struct sub_162098_s2;
struct sub_162590_s0;
struct sub_162590_s1;
struct sub_162590_s2;
struct sub_162648_s0;
struct sub_162648_s1;
struct sub_162648_s2;
extern "C" {
int sub_162098(struct sub_162098_s2 *p0);
int sub_162590(struct sub_162590_s2 *p0);
int sub_162648(struct sub_162648_s2 *p0);
int sub_162700(char *p0);
}

struct sub_162098_s0 {
    struct sub_162098_s1 *f_0;
};
struct sub_162098_s1 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_162098_s2 {
    char pad_0[0x10];
    struct sub_162098_s0 *f_10;
};

extern "C" {
extern unsigned char sub_11190(void *);
extern unsigned char sub_BEE48(void *, int, int);
}

extern "C" int sub_162098(struct sub_162098_s2 *p0)
{
    char *q0 = (char *)p0->f_10 + 0x258;
    if (q0 != 0 && sub_11190(q0) != 0) {
        return 0;
    }
    int r1 = ((int (*)(void *, int))((p0->f_10)->f_0)->f_58)(p0->f_10, 0x14);
    unsigned char r2 = sub_BEE48(p0->f_10, (int)r1, 1);
    return (unsigned char)r2;
}

struct sub_162590_s0 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_162590_s1 {
    struct sub_162590_s0 *f_0;
};
struct sub_162590_s2 {
    char pad_0[0x10];
    struct sub_162590_s1 *f_10;
};

extern "C" {
extern unsigned char sub_11190(void *);
extern unsigned char sub_BEE48(void *, int, int);
}

extern "C" int sub_162590(struct sub_162590_s2 *p0)
{
    char *q0 = (char *)p0->f_10 + 0x258;
    if (q0 != 0) {
        unsigned char r0 = sub_11190(q0);
        if (r0 == 0) {
            return 0;
        } else {
            int r1 =
                ((int (*)(void *, int))((p0->f_10)->f_0)->f_58)(p0->f_10, 8);
            unsigned char r2 = sub_BEE48(p0->f_10, (int)r1, 1);
            return (unsigned char)r2;
        }
    } else {
        return 0;
    }
}

struct sub_162648_s0 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_162648_s1 {
    struct sub_162648_s0 *f_0;
};
struct sub_162648_s2 {
    char pad_0[0x10];
    struct sub_162648_s1 *f_10;
};

extern "C" {
extern unsigned char sub_11190(void *);
extern unsigned char sub_BEE48(void *, int, int);
}

extern "C" int sub_162648(struct sub_162648_s2 *p0)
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

extern "C" int sub_162700(char *p0)
{
    if (*(const unsigned int *)(p0 + 0x14) != 2) {
        return 0;
    }
    unsigned char r0 = sub_162098((struct sub_162098_s2 *)p0);
    if (r0 == 0) {
        unsigned char r1 = sub_162648((struct sub_162648_s2 *)p0);
        if (r1 == 0) {
            unsigned char r2 = sub_162590((struct sub_162590_s2 *)p0);
            return (unsigned char)r2;
        }
    }
    return 1;
}
