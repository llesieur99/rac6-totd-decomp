/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_21EC58` calls `sub_21EC00`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_21EC00`
 * Address  : 0x0021EC00
 * Extent   : 0x0021EC00 .. 0x0021EC54 (84 bytes, 21 instructions)
 * Symbol   : `sub_21EC58`
 * Address  : 0x0021EC58
 * Extent   : 0x0021EC58 .. 0x0021ECBC (100 bytes, 25 instructions)
 * Callee   : `sub_827F38`, at 0x00827F38 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00896BA4, 0x00896BA8, 0x00896BAC, 0x00896BB0 (disc),
 *            the slots of the four TOC entries the file reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 184 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_21EC00.cpp
 *     disc: match: 84 bytes at 0x21EC00, and its TOC entries at 0x896BA4,
 *       0x896BA8, 0x896BAC, 0x896BB0
 *     disc: match: 100 bytes at 0x21EC58, and its TOC entries at 0x896BA4,
 *       0x896BA8, 0x896BAC, 0x896BB0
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
 * * `sub_21EC00`.  It writes 0x2FFFF into the 32-bit field at 0x24 of the
 *   object its first argument points to. It calls `sub_827F38` and passes
 *   it three arguments: the address 0x34 bytes into its first argument;
 *   0; and 6. It writes 0 into the byte at 0x3A of the object its first
 *   argument points to.
 * * `sub_21EC58`.  It writes nine fields, at offsets from 0x0 to 0x60 of
 *   three objects. It calls `sub_21EC00` and passes it its first
 *   argument.
 *
 * The TOC
 * -------
 * The functions read four entries of the TOC; they follow each other, but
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

struct sub_21EC58_s0;
struct sub_21EC58_s1;
struct sub_21EC58_s2;
struct sub_21EC58_s3;
extern "C" {
extern void sub_827F38(void *, int, int);
void sub_21EC00(char *p0);
void sub_21EC58(struct sub_21EC58_s3 *p0);
}

extern "C" void sub_21EC00(char *p0)
{
    char *q0 = (char *)p0 + 0x34;
    *(unsigned int *)((char *)p0 + 0x24) = 0x2FFFF;
    sub_827F38(q0, 0, 6);
    *(unsigned char *)((char *)p0 + 0x3A) = 0;
}

struct sub_21EC58_s0 {
    char pad_0[0x54];
    unsigned int f_54;
    float f_58;
    float f_5c;
    float f_60;
};
struct sub_21EC58_s1 {
    float f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_21EC58_s2 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_21EC58_s3 {
    char pad_0[0x14];
    char *f_14;
    char pad_18[0x10];
    unsigned int f_28;
    unsigned int f_2c;
};

extern "C" {
extern struct sub_21EC58_s2 g_10731D00[];
}

extern "C" void sub_21EC58(struct sub_21EC58_s3 *p0)
{
    char *v0 = p0->f_14;
    struct sub_21EC58_s1 *q0 = (struct sub_21EC58_s1 *)((char *)p0 + 0x18);
    struct sub_21EC58_s0 *q1 = (struct sub_21EC58_s0 *)(v0 + 0x1120);
    q1->f_54 = 2;
    q1->f_5c = -8.5f;
    q1->f_60 = -1.0f;
    q1->f_58 = 13.613568f;
    p0->f_28 = 0;
    p0->f_2c = 0;
    q0->f_0 = 0.0f;
    q0->f_8 = 1;
    q0->f_4 = g_10731D00->f_b4;
    sub_21EC00((char *)p0);
}
