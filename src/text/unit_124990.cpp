/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_124A80` calls `sub_124990`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_124990`
 * Address  : 0x00124990
 * Extent   : 0x00124990 .. 0x00124A80 (240 bytes, 60 instructions)
 * Symbol   : `sub_124A80`
 * Address  : 0x00124A80
 * Extent   : 0x00124A80 .. 0x00124AA4 (36 bytes, 9 instructions)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x00891C04 (disc), the first of the TOC entries the file
 *            reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 276 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x00891C04.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_124990.cpp
 *     disc: match: 240 bytes at 0x124990, and its TOC entries at 0x891C04
 *     disc: match: 36 bytes at 0x124A80, and its TOC entries at 0x891C04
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
 * * `sub_124990`.  It tests `v0 != 0 && p0->f_30 <= 0.0f`: when it holds,
 *   it calls a function through a pointer and `sub_BEE48` and tests
 *   again. It returns an `int`.
 * * `sub_124A80`.  It calls `sub_124990` and passes it its first
 *   argument. It returns the result of the first call.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x00891C04 on.  The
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
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (one of its two functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A parameter `sub_124A80` hands unchanged to a routine of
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

struct sub_124990_s0;
struct sub_124990_s1;
struct sub_124990_s2;
struct sub_124990_s3;
extern "C" {
int sub_124990(struct sub_124990_s3 *p0);
unsigned char sub_124A80(struct sub_124990_s3 *p0);
}

struct sub_124990_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
};

struct sub_124990_s0 {
    struct sub_124990_s2 *f_0;
};
struct sub_124990_s1 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_124990_s2 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_124990_s3 {
    char pad_0[0x10];
    struct sub_124990_s1 *f_10;
    char pad_14[0x1C];
    float f_30;
};

extern "C" {
extern void sub_11070(void *, void *);
extern void sub_137E0(void *, int);
extern unsigned char sub_BEE48(void *, int, int);
}

extern "C" int sub_124990(struct sub_124990_s3 *p0)
{
    int z = 0;
    char l0[16];
    struct sub_124990_l1 l1;
    struct sub_124990_s0 *v0 = (struct sub_124990_s0 *)p0->f_10;
    if (v0 != 0 && p0->f_30 <= 0.0f) {
        struct sub_124990_s2 *v1 = v0->f_0;
        char *v2 = v1->f_58;
        int r0 = ((int (*)(void *, int))v2)(v0, 8);
        struct sub_124990_s1 *v3 = p0->f_10;
        unsigned char r1 = sub_BEE48(v3, (int)r0, 1);
        if (r1 != 0) {
            sub_137E0(&l1, 0x19);
            l1.f_0 = v3->f_14;
            l1.f_64 = 1;
            sub_11070(l0, &l1);
            z = 1;
        }
    }
    return z;
}

extern "C" unsigned char sub_124A80(struct sub_124990_s3 *p0)
{
    unsigned char r0 = sub_124990(p0);
    return r0;
}
