/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Six functions of one source file: `sub_466E88` calls `sub_466E28`;
 * `sub_466EC0` calls `sub_466E88`; `sub_466EF8` calls `sub_466E88`;
 * `sub_4671A0` calls `sub_466EF8`; `sub_4674E8` calls `sub_466E88`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_466E28`
 * Address  : 0x00466E28
 * Extent   : 0x00466E28 .. 0x00466E88 (96 bytes, 24 instructions)
 * Symbol   : `sub_466E88`
 * Address  : 0x00466E88
 * Extent   : 0x00466E88 .. 0x00466EBC (52 bytes, 13 instructions)
 * Symbol   : `sub_466EC0`
 * Address  : 0x00466EC0
 * Extent   : 0x00466EC0 .. 0x00466EF8 (56 bytes, 14 instructions)
 * Symbol   : `sub_466EF8`
 * Address  : 0x00466EF8
 * Extent   : 0x00466EF8 .. 0x00466F14 (28 bytes, 7 instructions)
 * Symbol   : `sub_4671A0`
 * Address  : 0x004671A0
 * Extent   : 0x004671A0 .. 0x00467224 (132 bytes, 33 instructions)
 * Symbol   : `sub_4674E8`
 * Address  : 0x004674E8
 * Extent   : 0x004674E8 .. 0x004675A0 (184 bytes, 46 instructions)
 * Callee   : `sub_252318`, at 0x00252318 (disc)
 * Callee   : `sub_465CC0`, at 0x00465CC0 (disc)
 * Callee   : `sub_466738`, at 0x00466738 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A5F18 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 548 bytes of
 *            the six functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008A5F18.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_466E28.cpp
 *     disc: match: 96 bytes at 0x466E28, and its TOC entries at 0x8A5F18
 *     disc: match: 52 bytes at 0x466E88, and its TOC entries at 0x8A5F18
 *     disc: match: 56 bytes at 0x466EC0, and its TOC entries at 0x8A5F18
 *     disc: match: 28 bytes at 0x466EF8, and its TOC entries at 0x8A5F18
 *     disc: match: 132 bytes at 0x4671A0, and its TOC entries at 0x8A5F18
 *     disc: match: 184 bytes at 0x4674E8, and its TOC entries at 0x8A5F18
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
 * * `sub_466E28`.  It looks two entries up in a table by their handles,
 *   with a routine the compiler put in line. It tests
 *   `*(const unsigned int *)(p0 + 0x144) == 0`: when it holds, it sets
 *   the result to `0`; otherwise it sets the result. It returns a
 *   `char *`.
 * * `sub_466E88`.  It calls `sub_466E28`. It tests `r0 != 0`: when it
 *   holds, it returns a value; otherwise it returns `0`. It returns a
 *   `void *`.
 * * `sub_466EC0`.  It calls `sub_466E88`. It tests `r0 != 0`: when it
 *   holds, it returns a value; otherwise it returns `-1`. It returns an
 *   `int`.
 * * `sub_466EF8`.  It tests `*(const unsigned int *)(p0 + 0x110) == 2`:
 *   when it holds, it calls `sub_466E88` and returns `r0`; otherwise it
 *   returns `0`. It returns a `void *`.
 * * `sub_4671A0`.  It calls `sub_466EF8`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_465CC0` and `sub_466738` and tests again;
 *   otherwise it returns `0`. It returns an `int`.
 * * `sub_4674E8`.  It tests `p0->f_8 != 0`: when it holds, it calls
 *   `sub_252318`. It calls `sub_466E88`. It tests `r1 != 0`: when it
 *   holds, it calls a function through a pointer and tests again.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A5F18 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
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
 *   file without it fails (one of its six functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A parameter `sub_466E88`, `sub_466EC0` and `sub_4671A0`
 *   hands unchanged to a routine of the file has the type of the
 *   routine's parameter: as an integer, the compiler would extend it at
 *   the call, which the disc does not do.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_4674E8_s0;
struct sub_4674E8_s1;
struct sub_4674E8_s2;
struct sub_4674E8_s3;
extern "C" {
extern unsigned char sub_465CC0(unsigned int);
extern int sub_466738(void *, int);
char *sub_466E28(char *p0);
void *sub_466E88(char *p0);
int sub_466EC0(char *p0);
void *sub_466EF8(char *p0);
int sub_4671A0(char *p0);
void sub_4674E8(struct sub_4674E8_s3 *p0);
}

struct sub_466E28_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_466E28_table {
    struct sub_466E28_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

extern "C" {
extern struct sub_466E28_table g_1064FC80[];
}

static inline char *sub_466E28_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_466E28_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" char *sub_466E28(char *p0)
{
    char *rv0;
    if (*(const unsigned int *)(p0 + 0x144) == 0) {
        rv0 = 0;
    } else {
        char *v0 = sub_466E28_find(*(const unsigned int *)(p0 + 0x144));
        rv0 = sub_466E28_find(*(const unsigned int *)(p0 + 0x144));
    }
    return rv0;
}

extern "C" void *sub_466E88(char *p0)
{
    char *r0 = sub_466E28(p0);
    if (r0 != 0) {
        return (void *)(*(const unsigned int *)(r0 + 0x40));
    } else {
        return 0;
    }
}

extern "C" int sub_466EC0(char *p0)
{
    char *r0 = (char *)(sub_466E88(p0));
    if (r0 != 0) {
        char *v0 = *(char *const *)(r0 + 0x30);
        return *(const unsigned int *)v0;
    } else {
        return -1;
    }
}

extern "C" void *sub_466EF8(char *p0)
{
    if (*(const unsigned int *)(p0 + 0x110) == 2) {
        void *r0 = sub_466E88(p0);
        return r0;
    } else {
        return 0;
    }
}

extern "C" int sub_4671A0(char *p0)
{
    char *r0 = (char *)(sub_466EF8(p0));
    if (r0 != 0) {
        unsigned int v0 = *(const unsigned int *)(r0 + 0x30);
        unsigned char r1 = sub_465CC0(*(const unsigned int *)(r0 + 0x2C));
        int r2 = sub_466738((void *)v0, (unsigned char)r1);
        char *v1 = *(char *const *)(r0 + 0x14);
        if (*(const unsigned short *)(v1 + 0x50) != (r2 & 0xFFFF)) {
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

struct sub_4674E8_s0 {
    struct sub_4674E8_s1 *f_0;
    char pad_4[0x10];
    struct sub_4674E8_s2 *f_14;
};
struct sub_4674E8_s1 {
    char pad_0[0x54];
    char *f_54;
};
struct sub_4674E8_s2 {
    char pad_0[0x64];
    unsigned int f_64;
};
struct sub_4674E8_s3 {
    char pad_0[0x8];
    char *f_8;
    char pad_c[0x138];
    unsigned int f_144;
};

extern "C" {
extern void sub_252318(void *, unsigned int);
}

extern "C" void sub_4674E8(struct sub_4674E8_s3 *p0)
{
    if (p0->f_8 != 0) {
        sub_252318(p0->f_8, p0->f_144);
    }
    struct sub_4674E8_s0 *r1 =
        (struct sub_4674E8_s0 *)(sub_466E88((char *)p0));
    if (r1 != 0) {
        struct sub_4674E8_s1 *v0 = r1->f_0;
        char *v1 = v0->f_54;
        ((void (*)(void *))v1)(r1);
        struct sub_4674E8_s2 *v2 = r1->f_14;
        if (p0->f_144 == v2->f_64) {
            p0->f_144 = 0;
            return;
        }
    }
}
