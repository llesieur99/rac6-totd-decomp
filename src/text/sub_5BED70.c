/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls `sub_6159F8` and `sub_6158A0`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x005BED70
 * Extent   : 0x005BED70 .. 0x005BEE38 (200 bytes, 50 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6158A0`, at 0x006158A0 (disc)
 * Callee   : `sub_6159F8`, at 0x006159F8 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A8348 (disc), the first of the two TOC entries it reads
 * Global   : `g_1069068C`, at 0x1069068C (disc)
 * Global   : `g_10690690`, at 0x10690690 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 200 bytes at
 *            0x005BED70 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A8348.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5BED70.c
 *     disc: match: 200 bytes at 0x5BED70, and its TOC entries at 0x8A8348
 *
 * What the code does
 * ------------------
 * It calls `sub_6159F8`. It tests `t0`: when it holds, it calls
 * `sub_6158A0`.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r30,-0x7B14(r2)`.  The base is the module descriptor's for this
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
 * The locals `l0` and `l1` are in the frame of 144 bytes, above the 112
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
 * * The language.  The file is in C, though the game's own files are C++
 *   where this function lies: the same statements in C++ give other
 *   bytes, and no C++ form that gives the disc's is known
 *   (docs/COMPILER.md, the language of the game's files).
 * * The arguments of `sub_6158A0`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7`, `r9` is its own.
 * * The two halfwords.  The code hands a callee a word it keeps in its
 *   frame first, or puts together there from two halfwords: the compiler
 *   does so for a structure of two halfwords passed by value.
 *   `struct sub_5BED70_halves` stands for that structure, whose name and
 *   fields are not known (docs/COMPILER.md, a structure of two
 *   halfwords).
 * * The returned structure.  `sub_6159F8` returns `struct sub_5BED70_l1`:
 *   a structure comes back in memory, at an address the caller hands over
 *   as a hidden first argument, and the compiler gives it a slot after
 *   the locals, which the size of the disc's frame shows.  Only the
 *   fields the code reads are written; the structure's name and what else
 *   it holds are not known (docs/COMPILER.md, a structure returned in
 *   memory).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5BED70_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The condition held first.  `t0` holds the tests an `if` joins as one
 *   `_Bool` before the `if` reads it; the compiler then lays out the code
 *   the tests reach as the disc does, and `a && b` written in the `if`
 *   gives other bytes, in C as in C++ (docs/COMPILER.md, a condition held
 *   in a variable).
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
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_5BED70` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5BED70_halves {
    unsigned short f_0;
    unsigned short f_2;
};

struct sub_5BED70_l1 {
    unsigned short f_0;
    unsigned short f_2;
};

struct sub_5BED70_s0;
struct sub_5BED70_s0 {
    unsigned short f_0;
    unsigned short f_2;
};

extern struct sub_5BED70_s0 g_1069068C[];
extern unsigned int g_10690690;
extern void sub_6158A0(char *, struct sub_5BED70_halves);
extern struct sub_5BED70_l1 sub_6159F8(char *, int);

void sub_5BED70(int p0, int p1)
{
    struct sub_5BED70_halves l0;
    struct sub_5BED70_l1 l1;
    l1 = sub_6159F8(((p0 * 0x30) + g_10690690), p1);
    _Bool t0 =
        g_1069068C->f_0 != (l1.f_0 & 0xFFFF)
                || g_1069068C->f_2 != (l1.f_2 & 0xFFFF);
    if (t0) {
        l0.f_2 = l1.f_2;
        l0.f_0 = l1.f_0;
        sub_6158A0(((p0 * 0x30) + g_10690690), l0);
    }
}
