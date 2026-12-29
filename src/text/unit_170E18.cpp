/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_170E20` calls `sub_170E18`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_170E18`
 * Address  : 0x00170E18
 * Extent   : 0x00170E18 .. 0x00170E20 (8 bytes, 2 instructions)
 * Symbol   : `sub_170E20`
 * Address  : 0x00170E20
 * Extent   : 0x00170E20 .. 0x00170EE8 (200 bytes, 50 instructions)
 * Callee   : `sub_C8210`, at 0x000C8210 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00892E3C, 0x00892E40 (disc),
 *            the slots of the two TOC entries the file reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 208 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_170E18.cpp
 *     disc: match: 8 bytes at 0x170E18, and its TOC entries at 0x892E3C,
 *       0x892E40
 *     disc: match: 200 bytes at 0x170E20, and its TOC entries at 0x892E3C,
 *       0x892E40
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
 * * `sub_170E18`.  It returns the 32-bit value at offset 0x10 of the
 *   object, zero-extended.
 * * `sub_170E20`.  It calls `sub_170E18` and `sub_C8210` and a function
 *   through a pointer and writes eight fields.
 *
 * The TOC
 * -------
 * The functions read two entries of the TOC; they follow each other, but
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
 *   it fails (one of its two functions differs).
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

struct sub_170E20_s0;
struct sub_170E20_s1;
struct sub_170E20_s2;
struct sub_170E20_s3;
struct sub_170E20_s4;
struct sub_170E20_s5;
struct sub_170E20_s6;
struct sub_170E20_s7;
extern "C" {
unsigned int sub_170E18(const char *object);
void sub_170E20(struct sub_170E20_s7 *p0);
}

extern "C" unsigned int sub_170E18(const char *object)
{
    return *(const unsigned int *)(object + 0x10);
}

struct sub_170E20_s0 {
    char pad_0[0x99];
    unsigned char f_99;
};
struct sub_170E20_s1 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_170E20_s2 {
    char pad_0[0xB4];
    unsigned int f_b4;
};
struct sub_170E20_s3 {
    char pad_0[0x28];
    unsigned int f_28;
};
struct sub_170E20_s4 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_170E20_s5 {
    char pad_0[0x24];
    char *f_24;
};
struct sub_170E20_s6 {
    struct sub_170E20_s5 *f_0;
};
struct sub_170E20_s7 {
    char pad_0[0x10];
    struct sub_170E20_s6 *f_10;
    char pad_14[0x10];
    unsigned int f_24;
    char pad_28[0x30];
    float f_58;
};

extern "C" {
extern struct sub_170E20_s4 g_10731D00[];
extern void sub_C8210(void *);
}

extern "C" void sub_170E20(struct sub_170E20_s7 *p0)
{
    struct sub_170E20_s2 *r0 =
        (struct sub_170E20_s2 *)(sub_170E18((char *)p0));
    struct sub_170E20_s0 *q0 = (struct sub_170E20_s0 *)((char *)r0 + 0x860);
    r0->f_b4 = (r0->f_b4 & 0xFFFFFFFE);
    q0->f_99 = 0;
    sub_C8210(q0);
    struct sub_170E20_s6 *v0 = p0->f_10;
    struct sub_170E20_s5 *v1 = v0->f_0;
    char *v2 = v1->f_24;
    struct sub_170E20_s3 *r2 =
        (struct sub_170E20_s3 *)(((char * (*)(void *, int))v2)(v0, 0xE3));
    struct sub_170E20_s1 *q1 = (struct sub_170E20_s1 *)((char *)p0 + 0x14);
    r2->f_28 = (r2->f_28 | 0x1D);
    p0->f_58 = 1.0f;
    p0->f_24 = 1;
    q1->f_0 = 0;
    q1->f_8 = 1;
    q1->f_4 = g_10731D00->f_b4;
}
