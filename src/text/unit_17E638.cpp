/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_17E6B0` calls `sub_17E638`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_17E638`
 * Address  : 0x0017E638
 * Extent   : 0x0017E638 .. 0x0017E6B0 (120 bytes, 30 instructions)
 * Symbol   : `sub_17E6B0`
 * Address  : 0x0017E6B0
 * Extent   : 0x0017E6B0 .. 0x0017E6E4 (52 bytes, 13 instructions)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_C1158`, at 0x000C1158 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 172 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_17E638.cpp
 *     disc: match: 120 bytes at 0x17E638
 *     disc: match: 52 bytes at 0x17E6B0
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
 * * `sub_17E638`.  It calls `sub_137E0` and passes it two arguments: the
 *   address of a local of its frame and 62. It writes the 32-bit field at
 *   0x14 of its first argument into a local of its frame; it writes 1
 *   into a local of its frame; it writes 1 into a local of its frame. It
 *   then calls `sub_11070` and passes it two arguments: the address of a
 *   local of its frame and the address of a local of its frame. It copies
 *   a local of its frame to the 32-bit field at 0x810 of the object its
 *   first argument points to.
 * * `sub_17E6B0`.  It calls `sub_C1158` and passes it its first argument.
 *   It then calls `sub_17E638` and passes it its first argument.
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
 *   and uses.  A parameter `sub_17E6B0` hands unchanged to a routine of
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

extern "C" {
extern void sub_C1158(void *);
void sub_17E638(char *p0);
void sub_17E6B0(char *p0);
}

struct sub_17E638_l0 {
    unsigned int f_0;
    char pad_4[12];
};
struct sub_17E638_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
    char pad_7f[1];
};

extern "C" {
extern void sub_11070(struct sub_17E638_l0 *, void *);
extern void sub_137E0(void *, int);
}

extern "C" void sub_17E638(char *p0)
{
    struct sub_17E638_l0 l0;
    struct sub_17E638_l1 l1;
    sub_137E0(&l1, 0x3E);
    l1.f_7e = 1;
    l1.f_0 = *(const unsigned int *)(p0 + 0x14);
    l1.f_64 = 1;
    sub_11070(&l0, &l1);
    *(unsigned int *)(p0 + 0x810) = l0.f_0;
}

extern "C" void sub_17E6B0(char *p0)
{
    sub_C1158(p0);
    sub_17E638(p0);
}
