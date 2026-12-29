/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_39E2D8` calls `sub_39E1A0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_39E1A0`
 * Address  : 0x0039E1A0
 * Extent   : 0x0039E1A0 .. 0x0039E2D8 (312 bytes, 78 instructions)
 * Symbol   : `sub_39E2D8`
 * Address  : 0x0039E2D8
 * Extent   : 0x0039E2D8 .. 0x0039E2F0 (24 bytes, 6 instructions)
 * Callee   : `sub_24F658`, at 0x0024F658 (disc)
 * Callee   : `sub_2509D8`, at 0x002509D8 (disc)
 * Callee   : `sub_251848`, at 0x00251848 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A2D6C, 0x008A2D78 (disc),
 *            the slots of the two TOC entries the file reads
 * Global   : `g_1035E998`, at 0x1035E998 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 336 bytes of
 *            the two functions are reproduced at their addresses, and the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_39E1A0.cpp
 *     disc: match: 312 bytes at 0x39E1A0, and its TOC entries at 0x8A2D6C,
 *       0x8A2D78
 *     disc: match: 24 bytes at 0x39E2D8, and its TOC entries at 0x8A2D6C,
 *       0x8A2D78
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
 * * `sub_39E1A0`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It tests `p0->f_c0 != -1`: when it
 *   holds, it calls `sub_2509D8` and tests again.
 * * `sub_39E2D8`.  It tests `g_1035E998->f_0 != 0`: when it holds, it
 *   calls `sub_39E1A0`.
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
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (one of its two functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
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

struct sub_39E1A0_s0;
struct sub_39E1A0_s1;
struct sub_39E1A0_s2;
struct sub_39E1A0_s3;
struct sub_39E1A0_s4;
struct sub_39E2D8_s0;
extern "C" {
void sub_39E1A0(struct sub_39E1A0_s4 *p0, float f0, float f1);
void sub_39E2D8(float f0, float f1);
}

struct sub_39E1A0_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_39E1A0_table {
    struct sub_39E1A0_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_39E1A0_s0 {
    char pad_0[0x10];
    float f_10;
    float f_14;
};
struct sub_39E1A0_s1 {
    char pad_0[0x40];
    struct sub_39E1A0_s2 *f_40;
};
struct sub_39E1A0_s2 {
    char pad_0[0x14];
    struct sub_39E1A0_s3 *f_14;
};
struct sub_39E1A0_s3 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_39E1A0_s4 {
    char pad_0[0xC0];
    unsigned int f_c0;
};

extern "C" {
extern struct sub_39E1A0_table g_1064FC80[];
extern int sub_24F658(void *, void *);
extern int sub_2509D8(int, unsigned int *);
extern char *sub_251848(int);
}

static inline char *sub_39E1A0_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_39E1A0_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_39E1A0(struct sub_39E1A0_s4 *p0, float f0, float f1)
{
    unsigned int l0;
    if (p0->f_c0 != -1) {
        int r0 = sub_2509D8((unsigned short)p0->f_c0, &l0);
        if (r0 != 0) {
            int x27 = 0;
            do {
                struct sub_39E1A0_s1 *v0 = (struct sub_39E1A0_s1 *)(
                    sub_39E1A0_find(*(const unsigned int *)(((x27 << 2) +
                    l0))));
                struct sub_39E1A0_s2 *v1 = v0->f_40;
                struct sub_39E1A0_s0 *r1 =
                    (struct sub_39E1A0_s0 *)(sub_251848(0x6C0));
                char *q0 = (char *)v1 + 0x8;
                r1->f_14 = f0;
                r1->f_10 = f1;
                struct sub_39E1A0_s3 *v2 = v1->f_14;
                v2->f_68 = (v2->f_68 | 0x4000000);
                int r2 = sub_24F658(q0, r1);
                x27++;
            } while (r0 != x27);
        }
    }
}

struct sub_39E2D8_s0 {
    unsigned int f_0;
};

extern "C" {
extern struct sub_39E2D8_s0 g_1035E998[];
}

extern "C" void sub_39E2D8(float f0, float f1)
{
    if (g_1035E998->f_0 != 0) {
        sub_39E1A0((struct sub_39E1A0_s4 *)g_1035E998->f_0, f0, f1);
    }
}
