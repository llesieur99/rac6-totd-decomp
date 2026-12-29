/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_2D2878` calls `sub_2D1E80`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_2D1E80`
 * Address  : 0x002D1E80
 * Extent   : 0x002D1E80 .. 0x002D1EF8 (120 bytes, 30 instructions)
 * Symbol   : `sub_2D2878`
 * Address  : 0x002D2878
 * Extent   : 0x002D2878 .. 0x002D2990 (280 bytes, 70 instructions)
 * Callee   : `sub_24F748`, at 0x0024F748 (disc)
 * Callee   : `sub_24FB88`, at 0x0024FB88 (disc)
 * Callee   : `sub_250FA8`, at 0x00250FA8 (disc)
 * Callee   : `sub_463190`, at 0x00463190 (disc)
 * Callee   : `sub_465D00`, at 0x00465D00 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x0089F1D4 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10731400`, at 0x10731400 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 400 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x0089F1D4.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_2D1E80.cpp
 *     disc: match: 120 bytes at 0x2D1E80, and its TOC entries at 0x89F1D4
 *     disc: match: 280 bytes at 0x2D2878, and its TOC entries at 0x89F1D4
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
 * * `sub_2D1E80`.  It calls `sub_463190`. It tests a condition: when it
 *   holds, it returns a value; otherwise it returns `0`. It returns an
 *   `unsigned int`.
 * * `sub_2D2878`.  It calls `sub_24FB88`. It tests `(int)r0 != 0`: when
 *   it holds, it calls `sub_2D1E80` and tests again; otherwise it returns
 *   `0`. It returns an `int`.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x0089F1D4 on.  The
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

struct sub_2D2878_s0;
struct sub_2D2878_s1;
struct sub_2D2878_s2;
extern "C" {
unsigned int sub_2D1E80(int p0, unsigned int p1);
int sub_2D2878(int p0, int p1);
}

struct sub_2D1E80_a0 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_2D1E80_a1 {
    char pad_0[0xC];
    struct sub_2D1E80_a0 a[1];
};

extern "C" {
extern char *sub_463190(void);
}

extern "C" unsigned int sub_2D1E80(int p0, unsigned int p1)
{
    char *r0 = sub_463190();
    if (r0 != 0 && *(char *const *)(r0 + 0x48) != 0
            && *(const unsigned int *)((*(char *const *)(r0 + 0x48))
            + 0x6A4) > p1) {
        return ((struct sub_2D1E80_a1 *)(*(char *const *)(r0 + 0x48)))->a[p1
                + 46].f_14;
    } else {
        return 0;
    }
}

struct sub_2D2878_s0 {
    char pad_0[0x1A68];
    struct sub_2D2878_s2 *f_1a68;
};
struct sub_2D2878_s1 {
    unsigned int f_0;
};
struct sub_2D2878_s2 {
    char pad_0[0x420];
    unsigned int f_420;
};

extern "C" {
extern struct sub_2D2878_s1 g_10731400[];
extern void sub_24F748(void *, int);
extern char *sub_24FB88(void);
extern void sub_250FA8(unsigned int, int);
extern void sub_465D00(void *, void *);
}

extern "C" int sub_2D2878(int p0, int p1)
{
    struct sub_2D2878_s0 *r0 = (struct sub_2D2878_s0 *)sub_24FB88();
    if ((int)r0 != 0) {
        unsigned int v0 = (unsigned int)r0->f_1a68;
        int r1 = sub_2D1E80((int)p0, p1);
        struct sub_2D2878_s2 *v1 = r0->f_1a68;
        bool t0 =
            (int)v1->f_420 >= (int)r1
                    && (int)*(const unsigned char *)((v0 + (p0 * 0x14))
                    + 0x10) != 0;
        if (t0) {
            sub_465D00((void *)(v0 + (p0 * 0x14)), (void *)p1);
            sub_24F748(r0, (int)(-r1));
            sub_250FA8(g_10731400->f_0, 4);
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
