/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Four functions of one source file: `sub_1613E8` calls `sub_160800`;
 * `sub_1613E8` calls `sub_161258`; `sub_1613E8` calls `sub_161328`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_160800`
 * Address  : 0x00160800
 * Extent   : 0x00160800 .. 0x001608C8 (200 bytes, 50 instructions)
 * Symbol   : `sub_161258`
 * Address  : 0x00161258
 * Extent   : 0x00161258 .. 0x00161328 (208 bytes, 52 instructions)
 * Symbol   : `sub_161328`
 * Address  : 0x00161328
 * Extent   : 0x00161328 .. 0x001613E8 (192 bytes, 48 instructions)
 * Symbol   : `sub_1613E8`
 * Address  : 0x001613E8
 * Extent   : 0x001613E8 .. 0x00161468 (128 bytes, 32 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x00892AA4 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 728 bytes of
 *            the four functions are reproduced at their addresses, and
 *            the linked TOC entries hold what the disc's hold from
 *            0x00892AA4.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_160800.cpp
 *     disc: match: 200 bytes at 0x160800, and its TOC entries at 0x892AA4
 *     disc: match: 208 bytes at 0x161258, and its TOC entries at 0x892AA4
 *     disc: match: 192 bytes at 0x161328, and its TOC entries at 0x892AA4
 *     disc: match: 128 bytes at 0x1613E8, and its TOC entries at 0x892AA4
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
 * * `sub_160800`.  It tests `q0 != 0`: when it holds, it calls
 *   `sub_11190` and `sub_14000` and tests again; otherwise it returns
 *   `0`. It returns an `int`.
 * * `sub_161258`.  It tests a condition: when it holds, it returns `0`;
 *   otherwise it calls a function through a pointer and `sub_BEE48` and
 *   returns `(unsigned char)r2`. It returns an `int`.
 * * `sub_161328`.  It tests a condition: when it holds, it returns `0`;
 *   otherwise it calls a function through a pointer and `sub_BEE48` and
 *   returns `(unsigned char)r2`. It returns an `int`.
 * * `sub_1613E8`.  It calls `sub_161258`. It tests `r0 != 0`: when it
 *   holds, it returns `1`; otherwise it calls `sub_161328` and tests
 *   again. It returns an `int`.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x00892AA4 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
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
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (one of its four functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A parameter `sub_1613E8` hands unchanged to a routine of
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

struct sub_160800_s0;
struct sub_160800_s1;
struct sub_160800_s2;
struct sub_161258_s0;
struct sub_161258_s1;
struct sub_161258_s2;
struct sub_161328_s0;
struct sub_161328_s1;
struct sub_161328_s2;
struct sub_161328_s3;
extern "C" {
int sub_160800(struct sub_160800_s2 *p0);
int sub_161258(struct sub_161258_s2 *p0);
int sub_161328(struct sub_161328_s3 *p0);
int sub_1613E8(struct sub_161258_s2 *p0);
}

struct sub_160800_s0 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_160800_s1 {
    struct sub_160800_s0 *f_0;
};
struct sub_160800_s2 {
    char pad_0[0x10];
    struct sub_160800_s1 *f_10;
};

extern "C" {
extern char g_10731DA0[];
extern unsigned char sub_11190(void *);
extern unsigned char sub_14000(void *, void *, float);
extern unsigned char sub_BEE48(void *, int, int);
}

extern "C" int sub_160800(struct sub_160800_s2 *p0)
{
    char *v0 = (char *)p0->f_10;
    char *q0 = v0 + 0x258;
    if (q0 != 0) {
        unsigned char r0 = sub_11190(q0);
        char *q1 = (char *)p0 + 0xD4;
        bool t0 = r0 == 0 || sub_14000(g_10731DA0, q1, 1.0f) == 0;
        if (t0) {
            return 0;
        } else {
            struct sub_160800_s1 *v1 = p0->f_10;
            struct sub_160800_s0 *v2 = v1->f_0;
            char *v3 = v2->f_58;
            int r2 = ((int (*)(void *, int))v3)(v1, 7);
            unsigned char r3 = sub_BEE48(p0->f_10, (int)r2, 1);
            return (unsigned char)r3;
        }
    } else {
        return 0;
    }
}

struct sub_161258_s0 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_161258_s1 {
    struct sub_161258_s0 *f_0;
    char pad_4[0x298];
    unsigned int f_29c;
    char pad_2a0[0x254];
    unsigned int f_4f4;
    char pad_4f8[0x6C];
    unsigned int f_564;
};
struct sub_161258_s2 {
    char pad_0[0x10];
    struct sub_161258_s1 *f_10;
};

extern "C" {
extern unsigned char sub_11190(void *);
extern unsigned char sub_BEE48(void *, int, int);
}

extern "C" int sub_161258(struct sub_161258_s2 *p0)
{
    char *q0 = (char *)p0->f_10 + 0x258;
    if (q0 == 0 || sub_11190(q0) == 0
            || !((p0->f_10)->f_4f4 != -1 && (p0->f_10)->f_564 == 0
            && (p0->f_10)->f_29c <= 1))
        goto e0;
    {
        int r1 = ((int (*)(void *, int))((p0->f_10)->f_0)->f_58)(p0->f_10, 4);
        unsigned char r2 = sub_BEE48(p0->f_10, (int)r1, 1);
        return (unsigned char)r2;
    }
e0:
    return 0;
}

struct sub_161328_s0 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_161328_s1 {
    char pad_0[0x2A8];
    unsigned int f_2a8;
};
struct sub_161328_s2 {
    struct sub_161328_s0 *f_0;
};
struct sub_161328_s3 {
    char pad_0[0x10];
    struct sub_161328_s2 *f_10;
};

extern "C" {
extern unsigned char sub_11190(void *);
extern unsigned char sub_BEE48(void *, int, int);
}

extern "C" int sub_161328(struct sub_161328_s3 *p0)
{
    struct sub_161328_s1 *v0 = (struct sub_161328_s1 *)p0->f_10;
    char *q0 = (char *)v0 + 0x258;
    if (q0 == 0 || !(sub_11190(q0) != 0 && (v0->f_2a8 & 8) != 0))
        goto e0;
    {
        struct sub_161328_s2 *v1 = p0->f_10;
        struct sub_161328_s0 *v2 = v1->f_0;
        char *v3 = v2->f_58;
        int r1 = ((int (*)(void *, int))v3)(v1, 8);
        unsigned char r2 = sub_BEE48(p0->f_10, (int)r1, 1);
        return (unsigned char)r2;
    }
e0:
    return 0;
}

extern "C" int sub_1613E8(struct sub_161258_s2 *p0)
{
    unsigned char r0 = sub_161258(p0);
    if (r0 != 0) {
        return 1;
    } else {
        unsigned char r1 = sub_161328((struct sub_161328_s3 *)p0);
        if (r1 == 0) {
            unsigned char r2 = sub_160800((struct sub_160800_s2 *)p0);
            return (unsigned char)r2;
        } else {
            return 1;
        }
    }
}
