/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_2F3E28` calls `sub_2F3CE8`;
 * `sub_2F3EA8` calls `sub_2F3CE8`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_2F3CE8`
 * Address  : 0x002F3CE8
 * Extent   : 0x002F3CE8 .. 0x002F3E28 (320 bytes, 80 instructions)
 * Symbol   : `sub_2F3E28`
 * Address  : 0x002F3E28
 * Extent   : 0x002F3E28 .. 0x002F3EA8 (128 bytes, 32 instructions)
 * Symbol   : `sub_2F3EA8`
 * Address  : 0x002F3EA8
 * Extent   : 0x002F3EA8 .. 0x002F3F18 (112 bytes, 28 instructions)
 * Callee   : `sub_24ECB8`, at 0x0024ECB8 (disc)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_24F4F8`, at 0x0024F4F8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_253048`, at 0x00253048 (disc)
 * Callee   : `sub_2D1490`, at 0x002D1490 (disc)
 * Callee   : `sub_49E428`, at 0x0049E428 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x0089FBA4, 0x0089FBA8, 0x0089FBAC, 0x0089FBB0,
 *            0x0089FBB4 (disc),
 *            the slots of the five TOC entries the file reads
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 560 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_2F3CE8.cpp
 *     disc: match: 320 bytes at 0x2F3CE8, and its TOC entries at 0x89FBA4,
 *       0x89FBA8, 0x89FBAC, 0x89FBB0, 0x89FBB4
 *     disc: match: 128 bytes at 0x2F3E28, and its TOC entries at 0x89FBA4,
 *       0x89FBA8, 0x89FBAC, 0x89FBB0, 0x89FBB4
 *     disc: match: 112 bytes at 0x2F3EA8, and its TOC entries at 0x89FBA4,
 *       0x89FBA8, 0x89FBAC, 0x89FBB0, 0x89FBB4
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
 * * `sub_2F3CE8`.  It calls `sub_2D1490`. It tests `t0`: when it holds,
 *   it returns. It calls `sub_253048` and `sub_24F4F8` and writes three
 *   fields. It tests `v1->f_50 != 0xFFFF`: when it holds, it calls
 *   `sub_49E428` and tests again.
 * * `sub_2F3E28`.  It tests `p0->f_2c != 0`: when it holds, it calls
 *   `sub_24ECB8` and tests again.
 * * `sub_2F3EA8`.  It calls `sub_252E28` and passes it two arguments: the
 *   address of a local of its frame and 30. It writes the 32-bit field at
 *   0x14 of its first argument into a local of its frame; it writes 1
 *   into a local of its frame. It then calls `sub_24F0E8` and passes it
 *   two arguments: the address of a local of its frame and the address of
 *   a local of its frame. It then calls `sub_2F3CE8` and passes it its
 *   first argument.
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
 *   file without it fails (one of its three functions differs).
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

struct sub_2F3CE8_s0;
struct sub_2F3CE8_s1;
struct sub_2F3CE8_s2;
struct sub_2F3CE8_s3;
struct sub_2F3CE8_s4;
struct sub_2F3CE8_s5;
struct sub_2F3E28_s0;
struct sub_2F3EA8_s0;
extern "C" {
void sub_2F3CE8(struct sub_2F3CE8_s5 *p0);
void sub_2F3E28(struct sub_2F3E28_s0 *p0);
void sub_2F3EA8(struct sub_2F3EA8_s0 *p0);
}

struct sub_2F3CE8_s0 {
    char pad_0[0x5530];
    unsigned long long f_5530;
    char pad_5538[0x8];
    unsigned long long f_5540;
};
struct sub_2F3CE8_s1 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_2F3CE8_s2 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_2F3CE8_s3 {
    char pad_0[0x60];
    unsigned int f_60;
};
struct sub_2F3CE8_s4 {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[0x2E];
    struct sub_2F3CE8_s1 *f_80;
    char pad_84[0x4];
    struct sub_2F3CE8_s2 *f_88;
};
struct sub_2F3CE8_s5 {
    char pad_0[0x14];
    struct sub_2F3CE8_s4 *f_14;
    char pad_18[0x10];
    float f_28;
    float f_2c;
};

extern "C" {
extern struct sub_2F3CE8_s0 g_101EFB20[];
extern void sub_24F4F8(unsigned int, int);
extern void sub_253048(void *, int);
extern int sub_2D1490(void);
extern void sub_49E428(void *, void *);
}

extern "C" void sub_2F3CE8(struct sub_2F3CE8_s5 *p0)
{
    int r0 = sub_2D1490();
    char *q0 = (char *)p0 + 0x1E;
    bool t0 =
        r0 == 0xA
                && ((unsigned long long)g_101EFB20->f_5540
                & 0x20000000000000ULL) != 0
                && (g_101EFB20->f_5530 & 0x800000) == 0;
    if (t0) {
        return;
    }
    struct sub_2F3CE8_s3 *v0 = (struct sub_2F3CE8_s3 *)p0->f_14;
    p0->f_2c = 0.0f;
    p0->f_28 = 5.0f;
    v0->f_60 = 0;
    sub_253048(q0, 0);
    sub_24F4F8((unsigned int)p0->f_14, 0);
    struct sub_2F3CE8_s4 *v1 = p0->f_14;
    if (v1->f_50 != 0xFFFF) {
        struct sub_2F3CE8_s1 *v3 = v1->f_80;
        struct sub_2F3CE8_s2 *v2 = v1->f_88;
        sub_49E428(v3, v2);
        if (v3 != 0) {
            v3->f_79 = (v3->f_79 & 0xFFFFFFF7);
        }
        if (v2 != 0) {
            v2->f_79 = (v2->f_79 & 0xFFFFFFF7);
        }
    }
}

struct sub_2F3E28_s0 {
    char pad_0[0x28];
    float f_28;
    unsigned int f_2c;
};

extern "C" {
extern char g_10731DA0[];
extern void sub_24ECB8(void *, void *, float);
}

extern "C" void sub_2F3E28(struct sub_2F3E28_s0 *p0)
{
    char *q0 = (char *)p0 + 0x28;
    if (p0->f_2c != 0) {
        sub_24ECB8(g_10731DA0, q0, 1.0f);
        if (p0->f_28 <= 0.0f) {
            sub_2F3CE8((struct sub_2F3CE8_s5 *)p0);
        }
    }
}

struct sub_2F3EA8_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
};

struct sub_2F3EA8_s0 {
    char pad_0[0x14];
    unsigned int f_14;
};

extern "C" {
extern void sub_24F0E8(void *, void *);
extern void sub_252E28(void *, int);
}

extern "C" void sub_2F3EA8(struct sub_2F3EA8_s0 *p0)
{
    char l0[16];
    struct sub_2F3EA8_l1 l1;
    sub_252E28(&l1, 0x1E);
    l1.f_0 = p0->f_14;
    l1.f_64 = 1;
    sub_24F0E8(l0, &l1);
    sub_2F3CE8((struct sub_2F3CE8_s5 *)p0);
}
