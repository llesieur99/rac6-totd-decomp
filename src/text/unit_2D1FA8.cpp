/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_2D21A8` calls `sub_2D1FA8`;
 * `sub_2D21A8` calls `sub_2D20C8`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_2D1FA8`
 * Address  : 0x002D1FA8
 * Extent   : 0x002D1FA8 .. 0x002D2000 (88 bytes, 22 instructions)
 * Symbol   : `sub_2D20C8`
 * Address  : 0x002D20C8
 * Extent   : 0x002D20C8 .. 0x002D21A8 (224 bytes, 56 instructions)
 * Symbol   : `sub_2D21A8`
 * Address  : 0x002D21A8
 * Extent   : 0x002D21A8 .. 0x002D22E8 (320 bytes, 80 instructions)
 * Callee   : `sub_24FB88`, at 0x0024FB88 (disc)
 * Callee   : `sub_24FCB8`, at 0x0024FCB8 (disc)
 * Callee   : `sub_250FA8`, at 0x00250FA8 (disc)
 * Callee   : `sub_2D1860`, at 0x002D1860 (disc)
 * Callee   : `sub_463190`, at 0x00463190 (disc)
 * Callee   : `sub_4631F8`, at 0x004631F8 (disc)
 * Callee   : `sub_463270`, at 0x00463270 (disc)
 * Callee   : `sub_465CC0`, at 0x00465CC0 (disc)
 * Callee   : `sub_465CE0`, at 0x00465CE0 (disc)
 * Callee   : `sub_465E78`, at 0x00465E78 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x0089F1B8, 0x0089F1D4 (disc),
 *            the slots of the two TOC entries the file reads
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * Global   : `g_10731400`, at 0x10731400 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 632 bytes of
 *            the three functions are reproduced at their addresses, and
 *            the linked TOC entries hold what the disc's hold at their
 *            slots.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_2D1FA8.cpp
 *     disc: match: 88 bytes at 0x2D1FA8, and its TOC entries at 0x89F1B8,
 *       0x89F1D4
 *     disc: match: 224 bytes at 0x2D20C8, and its TOC entries at 0x89F1B8,
 *       0x89F1D4
 *     disc: match: 320 bytes at 0x2D21A8, and its TOC entries at 0x89F1B8,
 *       0x89F1D4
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
 * * `sub_2D1FA8`.  It calls `sub_463190`. It returns an `unsigned int`.
 * * `sub_2D20C8`.  It tests a condition: when it holds, it returns `0`;
 *   otherwise it calls `sub_465CC0` and tests again. It returns an `int`.
 * * `sub_2D21A8`.  It calls `sub_24FB88`. It tests a condition: when it
 *   holds, it returns `0`; otherwise it calls `sub_2D1FA8` and tests
 *   again. It returns an `int`.
 *
 * The TOC
 * -------
 * The functions read two entries of the TOC; they do not follow each
 * other.  The compiler writes a file's entries in the order of their
 * first use, function after function, so other functions of the game's
 * file read the entries between them first.  The gate compiles the file
 * to the compiler's assembly, gives each entry a section of its own and
 * places it at the slot whose entry holds the same value on the disc, and
 * compares the linked entries with the disc's; each one holds the address
 * of what the code names.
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
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A routine of the file a caller hands more arguments than
 *   it reads - `sub_2D1FA8` - takes them all: a parameter the code does
 *   not read changes none of its bytes, and C++ does not let a call hand
 *   more arguments than the definition takes.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_2D21A8_s0;
struct sub_2D21A8_s1;
struct sub_2D21A8_s2;
struct sub_2D21A8_s3;
struct sub_2D21A8_s4;
extern "C" {
extern char *sub_463190(void);
extern char g_101EFB20[];
extern unsigned char sub_2D1860(void);
extern unsigned int sub_4631F8(int);
extern unsigned char sub_463270(int);
extern unsigned char sub_465CC0(void *);
extern unsigned char sub_465CE0(void *);
unsigned int sub_2D1FA8(int p0);
int sub_2D20C8(int p0);
int sub_2D21A8(int p0);
}

extern "C" unsigned int sub_2D1FA8(int p0)
{
    char *r0 = sub_463190();
    if (r0 != 0 && *(char *const *)(r0 + 0x48) != 0
            && (*(const unsigned int *)(r0 + 0x18) & 3) == 0) {
        return *(const unsigned int *)((*(char *const *)(r0 + 0x48)) + 0x6B0);
    } else {
        return 0;
    }
}

struct sub_2D20C8_a0 {
    char pad_0[0x10];
    unsigned char f_10;
    char pad_11[0x3];
};

extern "C" int sub_2D20C8(int p0)
{
    if (((struct sub_2D20C8_a0 *)g_101EFB20)[p0].f_10 == 0) {
        return 0;
    } else {
        unsigned char r0 =
            sub_465CC0(&((struct sub_2D20C8_a0 *)g_101EFB20)[p0]);
        if (r0 != 0) {
            unsigned char r1 =
                sub_465CE0(&((struct sub_2D20C8_a0 *)g_101EFB20)[p0]);
            if (r1 == 0) {
                unsigned char r2 = sub_463270((int)p0);
                if (r2 != 0) {
                    unsigned char r3 = sub_2D1860();
                    if (r3 != 0) {
                        unsigned int r4 = sub_4631F8((int)p0);
                        if (r4 > 5) {
                            return 1;
                        } else {
                            return 0;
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
        } else {
            return 0;
        }
    }
}

struct sub_2D21A8_s0 {
    struct sub_2D21A8_s4 *f_0;
};
struct sub_2D21A8_s1 {
    char pad_0[0x1A68];
    struct sub_2D21A8_s3 *f_1a68;
};
struct sub_2D21A8_s2 {
    unsigned int f_0;
};
struct sub_2D21A8_s3 {
    char pad_0[0x41C];
    unsigned int f_41c;
};
struct sub_2D21A8_s4 {
    char pad_0[0x1C];
    char *f_1c;
};

extern "C" {
extern struct sub_2D21A8_s2 g_10731400[];
extern char *sub_24FB88(void);
extern void sub_24FCB8(void *, int);
extern void sub_250FA8(unsigned int, int);
extern void sub_465E78(void *);
}

extern "C" int sub_2D21A8(int p0)
{
    struct sub_2D21A8_s1 *r0 = (struct sub_2D21A8_s1 *)sub_24FB88();
    if ((int)r0 == 0 || (int)(unsigned char)sub_2D20C8((int)p0) == 0)
        goto e0;
    {
        unsigned int v0 = (unsigned int)r0->f_1a68;
        int r2 = sub_2D1FA8((int)p0);
        struct sub_2D21A8_s3 *v1 = r0->f_1a68;
        if ((int)v1->f_41c >= (int)r2) {
            sub_465E78((void *)(v0 + (p0 * 0x14)));
            sub_24FCB8(r0, (int)(-r2));
            unsigned char r5 = sub_463270((int)p0);
            struct sub_2D21A8_s0 *q0 =
                (struct sub_2D21A8_s0 *)((char *)r0 + 0x1E00);
            if ((int)r5 != 0) {
                struct sub_2D21A8_s4 *v2 = q0->f_0;
                char *v3 = v2->f_1c;
                ((void (*)(void *, int, int))v3)(q0, (int)p0, 0);
            }
            sub_250FA8(g_10731400->f_0, 4);
            return 1;
        } else {
            return 0;
        }
    }
e0:
    return 0;
}
