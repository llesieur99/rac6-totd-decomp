/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Six functions of one source file: `sub_1791E8` calls `sub_1791E0`;
 * `sub_1794E0` calls `sub_1791E0`; `sub_1795D0` calls `sub_179320`;
 * `sub_1795D0` calls `sub_179400`; `sub_1795D0` calls `sub_1794E0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_1791E0`
 * Address  : 0x001791E0
 * Extent   : 0x001791E0 .. 0x001791E8 (8 bytes, 2 instructions)
 * Symbol   : `sub_1791E8`
 * Address  : 0x001791E8
 * Extent   : 0x001791E8 .. 0x00179320 (312 bytes, 78 instructions)
 * Symbol   : `sub_179320`
 * Address  : 0x00179320
 * Extent   : 0x00179320 .. 0x00179400 (224 bytes, 56 instructions)
 * Symbol   : `sub_179400`
 * Address  : 0x00179400
 * Extent   : 0x00179400 .. 0x001794E0 (224 bytes, 56 instructions)
 * Symbol   : `sub_1794E0`
 * Address  : 0x001794E0
 * Extent   : 0x001794E0 .. 0x001795D0 (240 bytes, 60 instructions)
 * Symbol   : `sub_1795D0`
 * Address  : 0x001795D0
 * Extent   : 0x001795D0 .. 0x00179650 (128 bytes, 32 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_1CD5F8`, at 0x001CD5F8 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008930F4, 0x008930F8, 0x008930FC, 0x00893100,
 *            0x00893104 (disc),
 *            the slots of the five TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 1136 bytes of
 *            the six functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_1791E0.cpp
 *     disc: match: 8 bytes at 0x1791E0, and its TOC entries at 0x8930F4,
 *       0x8930F8, 0x8930FC, 0x893100, 0x893104
 *     disc: match: 312 bytes at 0x1791E8, and its TOC entries at 0x8930F4,
 *       0x8930F8, 0x8930FC, 0x893100, 0x893104
 *     disc: match: 224 bytes at 0x179320, and its TOC entries at 0x8930F4,
 *       0x8930F8, 0x8930FC, 0x893100, 0x893104
 *     disc: match: 224 bytes at 0x179400, and its TOC entries at 0x8930F4,
 *       0x8930F8, 0x8930FC, 0x893100, 0x893104
 *     disc: match: 240 bytes at 0x1794E0, and its TOC entries at 0x8930F4,
 *       0x8930F8, 0x8930FC, 0x893100, 0x893104
 *     disc: match: 128 bytes at 0x1795D0, and its TOC entries at 0x8930F4,
 *       0x8930F8, 0x8930FC, 0x893100, 0x893104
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
 * * `sub_1791E0`.  It returns the 32-bit field at 0x10 of its first
 *   argument.
 * * `sub_1791E8`.  It calls `sub_1791E0` and writes one field. It tests
 *   `q0 != 0`: when it holds, it calls `sub_11190` and tests again. It
 *   tests `r0->f_911 != 0`: when it holds, it calls `sub_11230` and
 *   writes two fields.
 * * `sub_179320`.  It calls `sub_11330`. It tests
 *   `r0 == 0 && p0->f_14 != -1`: when it holds, it returns `0`; otherwise
 *   it calls a function through a pointer and `sub_BEE48`, tests again
 *   and returns `(unsigned char)r3`. It returns an `int`.
 * * `sub_179400`.  It calls `sub_11330`. It tests
 *   `r0 == 0 && p0->f_14 != -1`: when it holds, it returns `0`; otherwise
 *   it tests again. It returns an `int`.
 * * `sub_1794E0`.  It calls `sub_11330`. It tests `t0`: when it holds, it
 *   calls `sub_1791E0` and tests again; otherwise it returns `0`. It
 *   returns an `int`.
 * * `sub_1795D0`.  It calls `sub_1794E0`. It tests `r0 != 0`: when it
 *   holds, it returns `1`; otherwise it calls `sub_179400` and tests
 *   again. It returns an `int`.
 *
 * The TOC
 * -------
 * The functions read five entries of the TOC; they follow each other, but
 * the code first reads them in another order than the disc lays them.
 * The compiler writes a file's entries in the order of their first use,
 * function after function, so another function of the game's file reads
 * one of them first, or the compiler's order of their first use is not
 * the code's.  The gate compiles the file to the compiler's assembly,
 * gives each entry a section of its own and places it at the slot whose
 * entry holds the same value on the disc, and compares the linked entries
 * with the disc's; each one holds the address of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (five of its six functions differ).
 * * The language.  The file is C++, as the game's own files are where
 *   these functions lie: classes and their destructors are found all
 *   around them, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime; it is not measured on the code.
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (two of its six functions differ).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.  The disc lays the
 *   file's TOC entries in another order than the one in which its code
 *   first reads them; what put them in that order - another function of
 *   the game's file, or the compiler's order of their first use - is not
 *   known, and the gate places each at its slot.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A parameter `sub_1795D0` hands unchanged to a routine of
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

struct sub_1791E8_s0;
struct sub_1791E8_s1;
struct sub_1791E8_s2;
struct sub_1791E8_s3;
struct sub_1791E8_s4;
struct sub_179320_s0;
struct sub_179320_s1;
struct sub_179320_s2;
struct sub_179400_s0;
struct sub_179400_s1;
struct sub_179400_s2;
struct sub_1794E0_s0;
struct sub_1794E0_s1;
struct sub_1794E0_s2;
extern "C" {
extern unsigned char sub_11190(void *);
extern void sub_11230(void *, void *, float, float, float);
extern unsigned char sub_11330(unsigned int);
extern unsigned char sub_BEE48(void *, int, int);
extern unsigned char sub_1CD5F8(void *);
void *sub_1791E0(const char *object);
void sub_1791E8(struct sub_1791E8_s4 *p0);
int sub_179320(struct sub_179320_s2 *p0);
int sub_179400(struct sub_179400_s2 *p0);
int sub_1794E0(struct sub_1794E0_s2 *p0);
int sub_1795D0(struct sub_1794E0_s2 *p0);
}

extern "C" void *sub_1791E0(const char *object)
{
    return (void *)(*(const unsigned int *)(object + 0x10));
}

struct sub_1791E8_s0 {
    char pad_0[0x911];
    unsigned char f_911;
};
struct sub_1791E8_s1 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_1791E8_s2 {
    char pad_0[0x54];
    struct sub_1791E8_s1 *f_54;
};
struct sub_1791E8_s3 {
    char pad_0[0x14];
    struct sub_1791E8_s2 *f_14;
};
struct sub_1791E8_s4 {
    char pad_0[0x10];
    struct sub_1791E8_s3 *f_10;
    unsigned int f_14;
};

extern "C" void sub_1791E8(struct sub_1791E8_s4 *p0)
{
    p0->f_14 = -1;
    struct sub_1791E8_s0 *r0 =
        (struct sub_1791E8_s0 *)(sub_1791E0((char *)p0));
    char *q0 = (char *)r0 + 0x258;
    if (q0 != 0) {
        unsigned char r1 = sub_11190(q0);
        if (r1 != 0) {
            if (r0->f_911 == 0) {
                struct sub_1791E8_s3 *v0 = p0->f_10;
                p0->f_14 = 0xE;
                struct sub_1791E8_s2 *v1 = v0->f_14;
                struct sub_1791E8_s1 *v2 = v1->f_54;
                char *v3 = v2->f_40;
                char *q1 = v3 + 0x1C0;
                sub_11230(v1, q1, 0.0f, 2.0f, 0.4f);
                r0->f_911 = 1;
            }
            return;
        }
    }
    if (r0->f_911 != 0) {
        struct sub_1791E8_s3 *v4 = p0->f_10;
        p0->f_14 = 0;
        struct sub_1791E8_s2 *v5 = v4->f_14;
        struct sub_1791E8_s1 *v6 = v5->f_54;
        char *v7 = v6->f_40;
        sub_11230(v5, v7, 0.0f, 1.0f, 0.1f);
        r0->f_911 = 0;
    }
}

struct sub_179320_s0 {
    struct sub_179320_s1 *f_0;
};
struct sub_179320_s1 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_179320_s2 {
    char pad_0[0x4];
    unsigned int f_4;
    char pad_8[0x8];
    struct sub_179320_s0 *f_10;
    unsigned int f_14;
};


extern "C" int sub_179320(struct sub_179320_s2 *p0)
{
    unsigned char r0 = sub_11330(p0->f_4);
    if (r0 == 0 && p0->f_14 != -1) {
        return 0;
    } else {
        char *q0 = (char *)p0->f_10 + 0x258;
        if (q0 != 0) {
            unsigned char r1 = sub_11190(q0);
            if (r1 == 0) {
            } else {
                return 0;
            }
        }
        int r2 = ((int (*)(void *, int))((p0->f_10)->f_0)->f_58)(p0->f_10, 3);
        unsigned char r3 = sub_BEE48(p0->f_10, (int)r2, 1);
        return (unsigned char)r3;
    }
}

struct sub_179400_s0 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_179400_s1 {
    struct sub_179400_s0 *f_0;
};
struct sub_179400_s2 {
    char pad_0[0x4];
    unsigned int f_4;
    char pad_8[0x8];
    struct sub_179400_s1 *f_10;
    unsigned int f_14;
};


extern "C" int sub_179400(struct sub_179400_s2 *p0)
{
    unsigned char r0 = sub_11330(p0->f_4);
    if (r0 == 0 && p0->f_14 != -1) {
        return 0;
    } else {
        char *q0 = (char *)p0->f_10 + 0x258;
        if (q0 != 0) {
            unsigned char r1 = sub_11190(q0);
            if (r1 != 0) {
                int r2 =
                    ((int (*)(void *, int))((p0->f_10)->f_0)->f_58)(p0->f_10,
                     0xF);
                unsigned char r3 = sub_BEE48(p0->f_10, (int)r2, 1);
                return (unsigned char)r3;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    }
}

struct sub_1794E0_s0 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_1794E0_s1 {
    struct sub_1794E0_s0 *f_0;
};
struct sub_1794E0_s2 {
    char pad_0[0x4];
    unsigned int f_4;
    char pad_8[0x8];
    struct sub_1794E0_s1 *f_10;
    unsigned int f_14;
};

extern "C" int sub_1794E0(struct sub_1794E0_s2 *p0)
{
    unsigned char r0 = sub_11330(p0->f_4);
    bool t0 = r0 != 0 || p0->f_14 == -1;
    if (t0) {
        char *r1 = (char *)(sub_1791E0((char *)p0));
        char *v0 = (char *)p0->f_10;
        char *q0 = v0 + 0x258;
        if (q0 != 0) {
            unsigned char r2 = sub_11190(q0);
            if (r2 != 0) {
                unsigned char r3 = sub_1CD5F8(r1);
                if (r3 != 0) {
                    struct sub_1794E0_s1 *v1 = p0->f_10;
                    struct sub_1794E0_s0 *v2 = v1->f_0;
                    char *v3 = v2->f_58;
                    int r4 = ((int (*)(void *, int))v3)(v1, 0xC);
                    unsigned char r5 = sub_BEE48(p0->f_10, (int)r4, 1);
                    return (unsigned char)r5;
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

extern "C" int sub_1795D0(struct sub_1794E0_s2 *p0)
{
    unsigned char r0 = sub_1794E0(p0);
    if (r0 != 0) {
        return 1;
    } else {
        unsigned char r1 = sub_179400((struct sub_179400_s2 *)p0);
        if (r1 == 0) {
            unsigned char r2 = sub_179320((struct sub_179320_s2 *)p0);
            return (unsigned char)r2;
        } else {
            return 1;
        }
    }
}
