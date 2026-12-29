/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5E65B8`
 * Address  : 0x005E65B8
 * Extent   : 0x005E65B8 .. 0x005E66C4 (268 bytes, 67 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5DCD58`, at 0x005DCD58 (disc)
 * Callee   : `sub_5EF2A8`, at 0x005EF2A8 (disc)
 * Callee   : `sub_81DDE0`, at 0x0081DDE0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A8B40 (disc), the first of the two TOC entries it reads
 * Global   : `g_100D6968`, at 0x100D6968 (disc)
 * Global   : `g_100D696C`, at 0x100D696C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 268 bytes at
 *            0x005E65B8 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A8B40.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5E65B8.cpp
 *     disc: match: 268 bytes at 0x5E65B8, and its TOC entries at 0x8A8B40
 *
 * What the code does
 * ------------------
 * It calls `sub_81DDE0` and passes it four arguments: the address of a
 * local of its frame; 0x100; the 32-bit field at 0x0 of the global
 * `g_100D6968`; and its fourth argument. It then calls `sub_81DDE0` and
 * passes it four arguments: the address of a local of its frame; 0x100;
 * the 32-bit field at 0x0 of the global `g_100D696C`; and its fourth
 * argument. It then calls `sub_5EF2A8` and passes it five arguments: 0;
 * the address of a local of its frame; the address of a local of its
 * frame; its sixth argument; and its fifth argument. It then calls
 * `sub_5EF2A8` and passes it five arguments: 1; its second argument; its
 * third argument; its sixth argument; and its fifth argument. It then
 * calls `sub_5DCD58` and passes it two arguments: its first argument and
 * its fifth argument.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r10,-0x731C(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address.
 *
 * The frame
 * ---------
 * The locals `l0` and `l1` are in the frame of 704 bytes, above the 112
 * bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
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
 * * The result of `sub_81DDE0`, which the code ignores.  The routine
 *   returns a value: another caller reads `r3` after it calls it
 *   (docs/COMPILER.md, an ignored result); the type of the value is not
 *   known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5E65B8_s0`, `struct sub_5E65B8_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_5E65B8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5E65B8_s0;
struct sub_5E65B8_s1;
struct sub_5E65B8_s0 {
    unsigned int f_0;
};
struct sub_5E65B8_s1 {
    unsigned int f_0;
};

extern "C" {
extern struct sub_5E65B8_s0 g_100D6968[];
extern struct sub_5E65B8_s1 g_100D696C[];
extern void sub_5DCD58(void *, void *);
extern void sub_5EF2A8(int, void *, void *, void *, void *);
extern int sub_81DDE0(void *, int, unsigned int, ...);
}

extern "C" void sub_5E65B8(int p0, int p1, int p2, int p3, int p4, int p5)
{
    char l0[256];
    char l1[256];
    sub_81DDE0(l0, 0x100, g_100D6968->f_0, p3);
    sub_81DDE0(l1, 0x100, g_100D696C->f_0, p3);
    sub_5EF2A8(0, l0, l1, (void *)p5, (void *)p4);
    sub_5EF2A8(1, (void *)p1, (void *)p2, (void *)p5, (void *)p4);
    sub_5DCD58((void *)p0, (void *)p4);
}
