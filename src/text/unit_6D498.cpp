/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_6EBA8` calls `sub_6D498`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_6D498`
 * Address  : 0x0006D498
 * Extent   : 0x0006D498 .. 0x0006D4D8 (64 bytes, 16 instructions)
 * Symbol   : `sub_6EBA8`
 * Address  : 0x0006EBA8
 * Extent   : 0x0006EBA8 .. 0x0006EC40 (152 bytes, 38 instructions)
 * Callee   : `sub_11D50`, at 0x00011D50 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x0088AC14 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_1006036C`, at 0x1006036C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 216 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x0088AC14.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_6D498.cpp
 *     disc: match: 64 bytes at 0x6D498, and its TOC entries at 0x88AC14
 *     disc: match: 152 bytes at 0x6EBA8, and its TOC entries at 0x88AC14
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
 * * `sub_6D498`.  It tests a condition: when it holds, it writes one
 *   field. It tests a condition: when it holds, it writes one field. It
 *   tests a condition: when it holds, it writes one field.
 * * `sub_6EBA8`.  It tests `p0->f_149 == 0`: when it holds, it writes two
 *   fields. It calls `sub_11D50` and a function through a pointer and
 *   `sub_6D498` and writes two fields.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x0088AC14 on.  The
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

struct sub_6EBA8_s0;
struct sub_6EBA8_s1;
struct sub_6EBA8_s2;
struct sub_6EBA8_s3;
extern "C" {
void sub_6D498(char *p0, char *p1);
void sub_6EBA8(struct sub_6EBA8_s3 *p0, char *p1);
}

extern "C" void sub_6D498(char *p0, char *p1)
{
    if (*(const unsigned char *)((char *)p1 + 0x78) != 0) {
        *(float *)((char *)p0 + 0x130) = *(const float *)((char *)p1 + 0x6C);
    }
    if (*(const unsigned char *)((char *)p1 + 0x79) != 0) {
        *(float *)((char *)p0 + 0x138) = *(const float *)((char *)p1 + 0x70);
    }
    if (*(const unsigned char *)((char *)p1 + 0x7A) != 0) {
        *(float *)((char *)p0 + 0x134) = *(const float *)((char *)p1 + 0x74);
    }
}

struct sub_6EBA8_s0 {
    struct sub_6EBA8_s2 *f_0;
};
struct sub_6EBA8_s1 {
    char pad_0[0x8];
    float f_8;
    char pad_c[0x4];
    float f_10;
};
struct sub_6EBA8_s2 {
    char pad_0[0x30];
    char *f_30;
};
struct sub_6EBA8_s3 {
    char pad_0[0x130];
    float f_130;
    float f_134;
    float f_138;
    char pad_13c[0xD];
    unsigned char f_149;
};

extern "C" {
extern struct sub_6EBA8_s1 g_1006036C[];
extern char *sub_11D50(void);
}

extern "C" void sub_6EBA8(struct sub_6EBA8_s3 *p0, char *p1)
{
    if (p0->f_149 == 0) {
        p0->f_130 = g_1006036C->f_8;
        p0->f_138 = g_1006036C->f_10;
    }
    p0->f_149 = 0;
    struct sub_6EBA8_s0 *r0 = (struct sub_6EBA8_s0 *)sub_11D50();
    struct sub_6EBA8_s2 *v0 = r0->f_0;
    char *v1 = v0->f_30;
    float r1 = ((float (*)(void *))v1)(r0);
    p0->f_134 = r1;
    sub_6D498((char *)p0, p1);
}
