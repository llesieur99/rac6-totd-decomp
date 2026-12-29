/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_3C2C08` calls `sub_3C2BE0`;
 * `sub_3C2C18` calls `sub_3C2BE0`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_3C2BE0`
 * Address  : 0x003C2BE0
 * Extent   : 0x003C2BE0 .. 0x003C2C04 (36 bytes, 9 instructions)
 * Symbol   : `sub_3C2C08`
 * Address  : 0x003C2C08
 * Extent   : 0x003C2C08 .. 0x003C2C18 (16 bytes, 4 instructions)
 * Symbol   : `sub_3C2C18`
 * Address  : 0x003C2C18
 * Extent   : 0x003C2C18 .. 0x003C2C1C (4 bytes, 1 instructions)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A38A8 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 56 bytes of the
 *            three functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008A38A8.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_3C2BE0.cpp
 *     disc: match: 36 bytes at 0x3C2BE0, and its TOC entries at 0x8A38A8
 *     disc: match: 16 bytes at 0x3C2C08, and its TOC entries at 0x8A38A8
 *     disc: match: 4 bytes at 0x3C2C18, and its TOC entries at 0x8A38A8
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
 * * `sub_3C2BE0`.  It writes three fields.
 * * `sub_3C2C08`.  It writes its second argument into the 32-bit field at
 *   0x38 of the object its first argument points to. It calls
 *   `sub_3C2BE0` and passes it its first argument.
 * * `sub_3C2C18`.  It forwards its arguments and return value to
 *   `sub_3C2BE0` with a single relative branch.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A38A8 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (one of its three functions differs).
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
 *   file without it fails (one of its three functions differs).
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

struct sub_3C2BE0_s0;
struct sub_3C2BE0_s1;
extern "C" {
void sub_3C2BE0(char *p0);
void sub_3C2C08(char *p0, unsigned int p1);
void sub_3C2C18(char *p0);
}

struct sub_3C2BE0_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_3C2BE0_s1 {
    char pad_0[0xB4];
    float f_b4;
};

extern "C" {
extern struct sub_3C2BE0_s1 g_10731D00[];
}

extern "C" void sub_3C2BE0(char *p0)
{
    struct sub_3C2BE0_s0 *q0 = (struct sub_3C2BE0_s0 *)(p0 + 0x2C);
    q0->f_0 = 1;
    q0->f_8 = 1;
    q0->f_4 = g_10731D00->f_b4;
}

extern "C" void sub_3C2C08(char *p0, unsigned int p1)
{
    *(unsigned int *)(p0 + 0x38) = p1;
    sub_3C2BE0(p0);
}

extern "C" void sub_3C2C18(char *p0)
{
    sub_3C2BE0(p0);
}
