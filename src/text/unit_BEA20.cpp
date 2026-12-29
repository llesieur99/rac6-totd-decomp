/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_BEB28` calls `sub_BEA20`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_BEA20`
 * Address  : 0x000BEA20
 * Extent   : 0x000BEA20 .. 0x000BEB28 (264 bytes, 66 instructions)
 * Symbol   : `sub_BEB28`
 * Address  : 0x000BEB28
 * Extent   : 0x000BEB28 .. 0x000BEB88 (96 bytes, 24 instructions)
 * Callee   : `sub_10370`, at 0x00010370 (disc)
 * Callee   : `sub_10570`, at 0x00010570 (disc)
 * Callee   : `sub_10A60`, at 0x00010A60 (disc)
 * Callee   : `sub_10B60`, at 0x00010B60 (disc)
 * Callee   : `sub_1E0EB0`, at 0x001E0EB0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x0089015C (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 360 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x0089015C.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_BEA20.cpp
 *     disc: match: 264 bytes at 0xBEA20, and its TOC entries at 0x89015C
 *     disc: match: 96 bytes at 0xBEB28, and its TOC entries at 0x89015C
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
 * * `sub_BEA20`.  It calls `sub_10370`. It runs rounds while
 *   `sub_10570(l0) != 0` holds: each round, it calls `sub_1E0EB0` and
 *   `sub_10B60` and tests again. It returns an `int`.
 * * `sub_BEB28`.  It tests `p0->f_554 != -1`: when it holds, it calls
 *   `sub_BEA20` and tests again. It returns an `int`.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x0089015C on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (both its functions differ).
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
 *   and uses.  A parameter `sub_BEA20` hands unchanged to a routine of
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

struct sub_BEA20_s0;
struct sub_BEA20_s1;
struct sub_BEA20_s2;
struct sub_BEB28_s0;
extern "C" {
int sub_BEA20(void *p0, int p1);
int sub_BEB28(struct sub_BEB28_s0 *p0);
}

struct sub_BEA20_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_BEA20_l1 {
    struct sub_BEA20_vec4 f_0;
};

struct sub_BEA20_s0 {
    char pad_0[0x14];
    struct sub_BEA20_s2 *f_14;
};
struct sub_BEA20_s1 {
    unsigned int f_0;
};
struct sub_BEA20_s2 {
    char pad_0[0x30];
    struct sub_BEA20_vec4 f_30;
};

extern "C" {
extern struct sub_BEA20_s1 g_10723AC0[];
extern void sub_10370(void *);
extern unsigned char sub_10570(void *);
extern void sub_10A60(void *);
extern int sub_10B60(void *, void *);
extern char *sub_1E0EB0(void *);
}

extern "C" int sub_BEA20(void *p0, int p1)
{
    char l0[16];
    struct sub_BEA20_l1 l1;
    sub_10370(l0);
    while (sub_10570(l0) != 0) {
        struct sub_BEA20_s0 *r2 = (struct sub_BEA20_s0 *)(sub_1E0EB0(l0));
        struct sub_BEA20_s2 *v0 = r2->f_14;
        l1.f_0 = v0->f_30;
        int r3 = sub_10B60(&l1, (void *)((p1 * 0x90) + g_10723AC0->f_0));
        if (r3 == 0) {
            sub_10A60(l0);
        } else {
            return 1;
        }
    }
    return 0;
}

struct sub_BEB28_s0 {
    char pad_0[0x554];
    unsigned int f_554;
};


extern "C" int sub_BEB28(struct sub_BEB28_s0 *p0)
{
    if (p0->f_554 != -1) {
        unsigned char r0 = sub_BEA20(p0, (int)p0->f_554);
        if (r0 != 0) {
            return 1;
        }
    }
    return 0;
}
