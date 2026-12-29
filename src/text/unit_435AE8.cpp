/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_435BD8` calls `sub_435AE8`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_435AE8`
 * Address  : 0x00435AE8
 * Extent   : 0x00435AE8 .. 0x00435BD8 (240 bytes, 60 instructions)
 * Symbol   : `sub_435BD8`
 * Address  : 0x00435BD8
 * Extent   : 0x00435BD8 .. 0x00435C60 (136 bytes, 34 instructions)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A51F0, 0x008A5208 (disc),
 *            the slots of the two TOC entries the file reads
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 376 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_435AE8.cpp
 *     disc: match: 240 bytes at 0x435AE8, and its TOC entries at 0x8A51F0,
 *       0x8A5208
 *     disc: match: 136 bytes at 0x435BD8, and its TOC entries at 0x8A51F0,
 *       0x8A5208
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
 * * `sub_435AE8`.  It tests `q0->f_0 == 0`: when it holds, it calls
 *   `sub_252E28` and `sub_24F0E8` and writes one field. It writes four
 *   fields. It tests `v0 != 0`: when it holds, it calls a function
 *   through a pointer.
 * * `sub_435BD8`.  It looks an entry up in a table by its handle, with a
 *   routine the compiler put in line. It tests `(p1 + 0x1) > 1`: when it
 *   holds, it tests again.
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

struct sub_435AE8_s0;
struct sub_435AE8_s1;
struct sub_435AE8_s2;
struct sub_435AE8_s3;
struct sub_435BD8_s0;
extern "C" {
void sub_435AE8(struct sub_435AE8_s3 *p0);
void sub_435BD8(int p0, unsigned int p1);
}

struct sub_435AE8_l0 {
    unsigned int f_0;
    char pad_4[12];
};
struct sub_435AE8_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
    char pad_7f[1];
};

struct sub_435AE8_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_435AE8_s1 {
    unsigned char f_0;
    char pad_1[0x3];
    char *f_4;
    unsigned int f_8;
};
struct sub_435AE8_s2 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_435AE8_s3 {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x24];
    unsigned int f_3c;
};

extern "C" {
extern struct sub_435AE8_s2 g_10731D00[];
extern void sub_24F0E8(struct sub_435AE8_l0 *, void *);
extern void sub_252E28(void *, int);
}

extern "C" void sub_435AE8(struct sub_435AE8_s3 *p0)
{
    struct sub_435AE8_l0 l0;
    struct sub_435AE8_l1 l1;
    struct sub_435AE8_s0 *q0 = (struct sub_435AE8_s0 *)((char *)p0 + 0x48);
    if (q0->f_0 == 0) {
        sub_252E28(&l1, 5);
        l1.f_7e = 1;
        l1.f_0 = p0->f_14;
        l1.f_64 = 1;
        sub_24F0E8(&l0, &l1);
        p0->f_3c = l0.f_0;
    }
    struct sub_435AE8_s1 *q1 = (struct sub_435AE8_s1 *)((char *)p0 + 0x54);
    q0->f_8 = 1;
    q0->f_0 = 2;
    q0->f_4 = g_10731D00->f_b4;
    char *v0 = q1->f_4;
    q1->f_0 = 1;
    if (v0 != 0) {
        ((void (*)(unsigned int))v0)(q1->f_8);
    }
}

struct sub_435BD8_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_435BD8_table {
    struct sub_435BD8_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_435BD8_s0 {
    char pad_0[0x40];
    char *f_40;
};

extern "C" {
extern struct sub_435BD8_table g_1064FC80[];
}

static inline char *sub_435BD8_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_435BD8_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_435BD8(int p0, unsigned int p1)
{
    if ((p1 + 0x1) > 1) {
        struct sub_435BD8_s0 *v0 =
            (struct sub_435BD8_s0 *)(sub_435BD8_find(p1));
        if (v0->f_40 != 0) {
            sub_435AE8((struct sub_435AE8_s3 *)v0->f_40);
        }
    }
}
