/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_62C188`
 * Address  : 0x0062C188
 * Extent   : 0x0062C188 .. 0x0062C208 (128 bytes, 32 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_769FF4`, at 0x00769FF4 (disc)
 * Callee   : `sub_76A4D0`, at 0x0076A4D0 (disc)
 * Callee   : `sub_76B3C0`, at 0x0076B3C0 (disc)
 * Callee   : `sub_76C450`, at 0x0076C450 (disc)
 * Callee   : `sub_76F208`, at 0x0076F208 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A94AC (disc), the TOC entry it reads
 * Strings  : 0x10029C90 (disc), the file's string literals
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 128 bytes at
 *            0x0062C188 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008A94AC and the linked strings are
 *            the disc's bytes at 0x10029C90.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_62C188.cpp
 *     disc: match: 128 bytes at 0x62C188, and its TOC entries at 0x8A94AC,
 *       and its strings at 0x10029C90
 *
 * What the code does
 * ------------------
 * It calls `sub_76B3C0` and `sub_769FF4` and `sub_76F208` and
 * `sub_76C450` and `sub_76A4D0`.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r5,-0x69B0(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a string is
 * relocated to the literal of the source, which the compiler writes with
 * the file's other strings, each on eight bytes, in the order of their
 * first use; the link places them at 0x10029C90, the `Strings` line, and
 * the gate compares their bytes with the disc's.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The language.  The file is C++, as the game's own files are where
 *   this function lies: classes and their destructors are found all
 *   around it, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_62C188_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_62C188` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_62C188_s0;
struct sub_62C188_s0 {
    char pad_0[0x1068];
    unsigned int f_1068;
    char pad_106c[0x24];
    unsigned int f_1090;
};

extern "C" {
extern char *sub_769FF4(unsigned int);
extern void sub_76A4D0(unsigned int);
extern void sub_76B3C0(unsigned int, unsigned int);
extern void sub_76C450(unsigned int, void *, const char *, int);
extern char *sub_76F208(void *);
}

extern "C" void sub_62C188(struct sub_62C188_s0 *p0)
{
    sub_76B3C0(p0->f_1068, p0->f_1090);
    unsigned int v0 = p0->f_1068;
    char *r1 = sub_769FF4(v0);
    char *r2 = sub_76F208(r1);
    sub_76C450(v0, r2, "reset", 0);
    sub_76A4D0(p0->f_1068);
}
