/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_174B60` calls `sub_174A70`;
 * `sub_174B60` calls `sub_174AF0`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_174A70`
 * Address  : 0x00174A70
 * Extent   : 0x00174A70 .. 0x00174AF0 (128 bytes, 32 instructions)
 * Symbol   : `sub_174AF0`
 * Address  : 0x00174AF0
 * Extent   : 0x00174AF0 .. 0x00174B5C (108 bytes, 27 instructions)
 * Symbol   : `sub_174B60`
 * Address  : 0x00174B60
 * Extent   : 0x00174B60 .. 0x00174BE0 (128 bytes, 32 instructions)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 364 bytes of
 *            the three functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_174A70.cpp
 *     disc: match: 128 bytes at 0x174A70
 *     disc: match: 108 bytes at 0x174AF0
 *     disc: match: 128 bytes at 0x174B60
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
 * * `sub_174A70`.  It tests `(p0->f_10)->f_4f4 != -1`: when it holds, it
 *   calls a function through a pointer and `sub_BEE48` and returns
 *   `(unsigned char)r1`; otherwise it returns `0`. It returns an `int`.
 * * `sub_174AF0`.  It calls a function through a pointer and `sub_BEE48`
 *   and returns `r1`. It returns an `unsigned char`.
 * * `sub_174B60`.  It tests `*(const unsigned char *)(p0 + 0xA8) == 0`:
 *   when it holds, it returns `0`; otherwise it calls `sub_174A70` and
 *   tests again. It returns an `int`.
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

struct sub_174A70_s0;
struct sub_174A70_s1;
struct sub_174A70_s2;
struct sub_174AF0_s0;
struct sub_174AF0_s1;
struct sub_174AF0_s2;
extern "C" {
int sub_174A70(struct sub_174A70_s2 *p0);
unsigned char sub_174AF0(struct sub_174AF0_s2 *p0);
int sub_174B60(char *p0);
}

struct sub_174A70_s0 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_174A70_s1 {
    struct sub_174A70_s0 *f_0;
    char pad_4[0x4F0];
    unsigned int f_4f4;
};
struct sub_174A70_s2 {
    char pad_0[0x10];
    struct sub_174A70_s1 *f_10;
};

extern "C" {
extern unsigned char sub_BEE48(void *, int, int);
}

extern "C" int sub_174A70(struct sub_174A70_s2 *p0)
{
    if ((p0->f_10)->f_4f4 != -1) {
        int r0 = ((int (*)(void *, int))((p0->f_10)->f_0)->f_58)(p0->f_10, 5);
        unsigned char r1 = sub_BEE48(p0->f_10, (int)r0, 1);
        return (unsigned char)r1;
    } else {
        return 0;
    }
}

struct sub_174AF0_s0 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_174AF0_s1 {
    struct sub_174AF0_s0 *f_0;
};
struct sub_174AF0_s2 {
    char pad_0[0x10];
    struct sub_174AF0_s1 *f_10;
};

extern "C" {
extern unsigned char sub_BEE48(void *, int, int);
}

extern "C" unsigned char sub_174AF0(struct sub_174AF0_s2 *p0)
{
    int r0 = ((int (*)(void *, int))((p0->f_10)->f_0)->f_58)(p0->f_10, 8);
    unsigned char r1 = sub_BEE48(p0->f_10, (int)r0, 1);
    return r1;
}

extern "C" int sub_174B60(char *p0)
{
    if (*(const unsigned char *)(p0 + 0xA8) == 0) {
        return 0;
    } else {
        unsigned char r0 = sub_174A70((struct sub_174A70_s2 *)p0);
        if (r0 == 0) {
            unsigned char r1 = sub_174AF0((struct sub_174AF0_s2 *)p0);
            return (unsigned char)r1;
        } else {
            return 1;
        }
    }
}
