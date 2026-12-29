/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Five functions of one source file: `sub_3BA5B8` calls `sub_3BA250`;
 * `sub_3BA5B8` calls `sub_3BA350`; `sub_3BA5B8` calls `sub_3BA530`;
 * `sub_3BA658` calls `sub_3BA250`; `sub_3BA658` calls `sub_3BA530`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_3BA250`
 * Address  : 0x003BA250
 * Extent   : 0x003BA250 .. 0x003BA350 (256 bytes, 64 instructions)
 * Symbol   : `sub_3BA350`
 * Address  : 0x003BA350
 * Extent   : 0x003BA350 .. 0x003BA3BC (108 bytes, 27 instructions)
 * Symbol   : `sub_3BA530`
 * Address  : 0x003BA530
 * Extent   : 0x003BA530 .. 0x003BA5B8 (136 bytes, 34 instructions)
 * Symbol   : `sub_3BA5B8`
 * Address  : 0x003BA5B8
 * Extent   : 0x003BA5B8 .. 0x003BA658 (160 bytes, 40 instructions)
 * Symbol   : `sub_3BA658`
 * Address  : 0x003BA658
 * Extent   : 0x003BA658 .. 0x003BA720 (200 bytes, 50 instructions)
 * Callee   : `sub_24ECB8`, at 0x0024ECB8 (disc)
 * Callee   : `sub_24FA48`, at 0x0024FA48 (disc)
 * Callee   : `sub_251538`, at 0x00251538 (disc)
 * Callee   : `sub_252218`, at 0x00252218 (disc)
 * Callee   : `sub_493258`, at 0x00493258 (disc)
 * Callee   : `sub_494208`, at 0x00494208 (disc)
 * Callee   : `sub_494348`, at 0x00494348 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A3670, 0x008A367C, 0x008A3680, 0x008A3684,
 *            0x008A3698, 0x008A369C (disc),
 *            the slots of the six TOC entries the file reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 860 bytes of
 *            the five functions are reproduced at their addresses, and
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_3BA250.cpp
 *     disc: match: 256 bytes at 0x3BA250, and its TOC entries at 0x8A3670,
 *       0x8A367C, 0x8A3680, 0x8A3684, 0x8A3698, 0x8A369C
 *     disc: match: 108 bytes at 0x3BA350, and its TOC entries at 0x8A3670,
 *       0x8A367C, 0x8A3680, 0x8A3684, 0x8A3698, 0x8A369C
 *     disc: match: 136 bytes at 0x3BA530, and its TOC entries at 0x8A3670,
 *       0x8A367C, 0x8A3680, 0x8A3684, 0x8A3698, 0x8A369C
 *     disc: match: 160 bytes at 0x3BA5B8, and its TOC entries at 0x8A3670,
 *       0x8A367C, 0x8A3680, 0x8A3684, 0x8A3698, 0x8A369C
 *     disc: match: 200 bytes at 0x3BA658, and its TOC entries at 0x8A3670,
 *       0x8A367C, 0x8A3680, 0x8A3684, 0x8A3698, 0x8A369C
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
 * * `sub_3BA250`.  It calls `sub_24FA48` and `sub_251538`. It tests
 *   `r1 == 0`: when it holds, it returns `0`; otherwise it calls
 *   `sub_252218` and tests again. It returns an `int`.
 * * `sub_3BA350`.  It calls `sub_494348` and writes three fields.
 * * `sub_3BA530`.  It calls `sub_494208` and writes three fields. It
 *   tests `r0 != 0`: when it holds, it calls `sub_494348`.
 * * `sub_3BA5B8`.  It calls `sub_24ECB8`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_3BA250` and tests again.
 * * `sub_3BA658`.  It calls `sub_494208`. It tests `r0 == 1`: when it
 *   holds, it calls `sub_493258` and tests again. It calls `sub_3BA250`.
 *   It tests `r1 != 0`: when it holds, it calls `sub_3BA530`.
 *
 * The TOC
 * -------
 * The functions read six entries of the TOC; they do not follow each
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
 *   these functions lie: classes and their destructors are found all
 *   around them, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime; it is not measured on the code.
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (three of its five functions differ).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  The functions view `g_10731D00` through two structs; one
 *   file declares an object once, so its struct has the members of both,
 *   at their offsets.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_3BA350_s0;
struct sub_3BA350_s1;
struct sub_3BA350_s2;
struct sub_3BA350_s3;
struct sub_3BA350_s4;
struct sub_3BA530_s0;
struct sub_3BA530_s2;
struct sub_3BA530_s3;
struct sub_3BA530_s4;
struct sub_3BA658_s0;
struct sub_3BA658_s1;
struct sub_3BA658_s2;
extern "C" {
extern void sub_24FA48(void *);
extern unsigned char sub_251538(void *);
extern char *sub_252218(void *);
extern char g_10731DA0[];
extern unsigned char sub_24ECB8(void *, void *, float);
int sub_3BA250(char *p0, float f0);
void sub_3BA350(struct sub_3BA350_s4 *p0);
void sub_3BA530(struct sub_3BA530_s4 *p0);
void sub_3BA5B8(char *p0);
void sub_3BA658(struct sub_3BA658_s2 *p0);
}

extern "C" int sub_3BA250(char *p0, float f0)
{
    char l0[16];
    sub_24FA48(l0);
    unsigned char r1 = sub_251538(l0);
    if (r1 == 0) {
        return 0;
    } else {
        char *r2 = sub_252218(l0);
        char *v0 = *(char *const *)(p0 + 0x14);
        char *q0 = v0 + 0x30;
        char *v1 = *(char *const *)(r2 + 0x14);
        char *q1 = v1 + 0x30;
        if ((((*(const float *)(q1 + 0x8) - *(const float *)(q0 + 0x8))
                * (*(const float *)(q1 + 0x8) - *(const float *)(q0 + 0x8)))
                + (((*(const float *)q1 - *(const float *)q0)
                * (*(const float *)q1 - *(const float *)q0))
                + ((*(const float *)(q1 + 0x4) - *(const float *)(q0 + 0x4))
                * (*(const float *)(q1 + 0x4)
                - *(const float *)(q0 + 0x4))))) < f0) {
            return 1;
        } else {
            return 0;
        }
    }
}

struct sub_3BA350_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_3BA350_s1 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_3BA350_s2 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_3BA350_s3 {
    char pad_0[0x54];
    struct sub_3BA350_s2 *f_54;
};
struct sub_3BA350_s4 {
    char pad_0[0x14];
    struct sub_3BA350_s3 *f_14;
};

extern "C" {
extern struct sub_3BA350_s1 g_10731D00[];
extern void sub_494348(void *, void *, float, float, float);
}

extern "C" void sub_3BA350(struct sub_3BA350_s4 *p0)
{
    struct sub_3BA350_s0 *q0 = (struct sub_3BA350_s0 *)((char *)p0 + 0x6C);
    q0->f_0 = 0;
    q0->f_8 = 1;
    q0->f_4 = g_10731D00->f_b4;
    struct sub_3BA350_s3 *v0 = p0->f_14;
    struct sub_3BA350_s2 *v1 = v0->f_54;
    char *v2 = v1->f_40;
    char *q1 = v2 + 0x20;
    sub_494348(v0, q1, 0.0f, 1.0f, 0.05f);
}

struct sub_3BA530_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_3BA530_s2 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_3BA530_s3 {
    char pad_0[0x54];
    struct sub_3BA530_s2 *f_54;
};
struct sub_3BA530_s4 {
    char pad_0[0x14];
    struct sub_3BA530_s3 *f_14;
};

extern "C" {
extern struct sub_3BA350_s1 g_10731D00[];
extern int sub_494208(void *);
extern void sub_494348(void *, void *, float, float, float);
}

extern "C" void sub_3BA530(struct sub_3BA530_s4 *p0)
{
    struct sub_3BA530_s0 *q0 = (struct sub_3BA530_s0 *)((char *)p0 + 0x6C);
    q0->f_0 = 1;
    q0->f_8 = 1;
    q0->f_4 = g_10731D00->f_b4;
    int r0 = sub_494208(p0->f_14);
    if (r0 != 0) {
        char *q1 = ((p0->f_14)->f_54)->f_40 + 0x60;
        sub_494348(p0->f_14, q1, 0.0f, 1.0f, 0.05f);
    }
}

extern "C" void sub_3BA5B8(char *p0)
{
    char *q0 = p0 + 0x78;
    unsigned char r0 = sub_24ECB8(g_10731DA0, q0, 1.0f);
    if (r0 != 0) {
        unsigned char r1 = sub_3BA250(p0, 12.0f);
        if (r1 != 0) {
            sub_3BA530((struct sub_3BA530_s4 *)p0);
        } else {
            sub_3BA350((struct sub_3BA350_s4 *)p0);
        }
    }
}

struct sub_3BA658_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_3BA658_s1 {
    char pad_0[0x54];
    struct sub_3BA658_s0 *f_54;
};
struct sub_3BA658_s2 {
    char pad_0[0x14];
    struct sub_3BA658_s1 *f_14;
};

extern "C" {
extern unsigned char sub_493258(void *);
extern int sub_494208(void *);
extern void sub_494348(void *, void *, float, float, float);
}

extern "C" void sub_3BA658(struct sub_3BA658_s2 *p0)
{
    int r0 = sub_494208(p0->f_14);
    if (r0 == 1) {
        unsigned char r3 = sub_493258(p0->f_14);
        if (r3 != 0) {
            char *q0 = ((p0->f_14)->f_54)->f_40 + 0x40;
            sub_494348(p0->f_14, q0, 0.0f, 1.0f, 0.05f);
        }
    }
    unsigned char r1 = sub_3BA250((char *)p0, 12.0f);
    if (r1 != 0) {
        sub_3BA530((struct sub_3BA530_s4 *)p0);
    }
}
