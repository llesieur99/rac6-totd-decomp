/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_466498` calls `sub_466300`;
 * `sub_466540` calls `sub_466300`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_466300`
 * Address  : 0x00466300
 * Extent   : 0x00466300 .. 0x004663D0 (208 bytes, 52 instructions)
 * Symbol   : `sub_466498`
 * Address  : 0x00466498
 * Extent   : 0x00466498 .. 0x004664C0 (40 bytes, 10 instructions)
 * Symbol   : `sub_466540`
 * Address  : 0x00466540
 * Extent   : 0x00466540 .. 0x00466568 (40 bytes, 10 instructions)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A5F04 (disc), the first of the TOC entries the file
 *            reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 288 bytes of
 *            the three functions are reproduced at their addresses, and
 *            the linked TOC entries hold what the disc's hold from
 *            0x008A5F04.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_466300.cpp
 *     disc: match: 208 bytes at 0x466300, and its TOC entries at 0x8A5F04
 *     disc: match: 40 bytes at 0x466498, and its TOC entries at 0x8A5F04
 *     disc: match: 40 bytes at 0x466540, and its TOC entries at 0x8A5F04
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
 * * `sub_466300`.  It runs a round `v0->f_6a4` times: each round, it
 *   tests again. It returns an `unsigned long long`.
 * * `sub_466498`.  It calls `sub_466300` and passes it four arguments:
 *   its first argument; the 32-bit field at 0x0 of the object at the sum
 *   of the 32-bit field at 0x48 of its first argument and a value
 *   computed from its second argument; 7; and its third argument.
 * * `sub_466540`.  It calls `sub_466300` and passes it four arguments:
 *   its first argument; the 32-bit field at 0x0 of the object at the sum
 *   of the 32-bit field at 0x48 of its first argument and a value
 *   computed from its second argument; 10; and its third argument.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A5F04 on.  The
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

struct sub_466300_s0;
struct sub_466300_s1;
struct sub_466498_s0;
struct sub_466540_s0;
extern "C" {
unsigned long long sub_466300(struct sub_466300_s1 *p0,
                              unsigned int p1,
                              int p2,
                              unsigned int p3);
void sub_466498(struct sub_466498_s0 *p0, int p1, unsigned int p2);
void sub_466540(struct sub_466540_s0 *p0, int p1, unsigned int p2);
}

struct sub_466300_a0 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_466300_a1 {
    char pad_0[0x450];
    struct sub_466300_a0 a[1];
};
struct sub_466300_a2 {
    unsigned int f_0;
    char pad_4[0x14];
};
struct sub_466300_a3 {
    char pad_0[0x468];
    struct sub_466300_a2 a[1];
};
struct sub_466300_a4 {
    char pad_0[0x4];
    float f_4;
    char pad_8[0x10];
};
struct sub_466300_a5 {
    char pad_0[0x468];
    struct sub_466300_a4 a[1];
};

struct sub_466300_s0 {
    char pad_0[0x6A4];
    unsigned int f_6a4;
};
struct sub_466300_s1 {
    char pad_0[0x48];
    struct sub_466300_s0 *f_48;
};

extern "C" unsigned long long sub_466300(struct sub_466300_s1 *p0,
                                         unsigned int p1,
                                         int p2,
                                         unsigned int p3)
{
    struct sub_466300_s0 *v0 = p0->f_48;
    unsigned int x7 = p1;
    unsigned int x9 = 0x64;
    unsigned int x11;
    for (x11 = 0; x11 < v0->f_6a4; x11++) {
        bool t0 =
            ((1 << x11) & p3) != 0
                    && ((struct sub_466300_a1 *)v0)->a[x11].f_14 == p2;
        if (t0) {
            if (((struct sub_466300_a3 *)v0)->a[x11].f_0 != 0) {
                x9 = (x9 + (long long)(((struct sub_466300_a5
                    *)v0)->a[x11].f_4 * 100.0f));
            } else {
                x7 =
                    (x7 + (long long)((struct sub_466300_a5 *)v0)->a[x11].f_4);
            }
        }
    }
    return ((unsigned int)(x7 * x9) / (unsigned int)0x64);
}

struct sub_466498_a0 {
    unsigned int a[1];
};

struct sub_466498_s0 {
    char pad_0[0x48];
    char *f_48;
};


extern "C" void sub_466498(struct sub_466498_s0 *p0, int p1, unsigned int p2)
{
    char *v0 = p0->f_48;
    sub_466300((struct sub_466300_s1 *)p0,
               ((struct sub_466498_a0 *)v0)->a[p1 + 100],
               7,
               p2);
}

struct sub_466540_a0 {
    unsigned int a[1];
};

struct sub_466540_s0 {
    char pad_0[0x48];
    char *f_48;
};


extern "C" void sub_466540(struct sub_466540_s0 *p0, int p1, unsigned int p2)
{
    char *v0 = p0->f_48;
    sub_466300((struct sub_466300_s1 *)p0,
               ((struct sub_466540_a0 *)v0)->a[p1 + 200],
               0xA,
               p2);
}
