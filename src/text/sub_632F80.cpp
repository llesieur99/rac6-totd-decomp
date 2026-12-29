/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_632F80`
 * Address  : 0x00632F80
 * Extent   : 0x00632F80 .. 0x00633080 (256 bytes, 64 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_636F30`, at 0x00636F30 (disc)
 * Callee   : `sub_637218`, at 0x00637218 (disc)
 * Callee   : `sub_769FCC`, at 0x00769FCC (disc)
 * Callee   : `sub_782CC0`, at 0x00782CC0 (disc)
 * Callee   : `sub_785B04`, at 0x00785B04 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A9578 (disc), the first of the two TOC entries it reads
 * Global   : `g_107225CC`, at 0x107225CC (disc)
 * Global   : `g_10731E64`, at 0x10731E64 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 256 bytes at
 *            0x00632F80 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A9578.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_632F80.cpp
 *     disc: match: 256 bytes at 0x632F80, and its TOC entries at 0x8A9578
 *
 * What the code does
 * ------------------
 * It calls `sub_769FCC` and `sub_785B04`. It tests `r1->f_0 != 0`: when
 * it holds, it calls `sub_636F30` and tests again.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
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
 * `lwz r28,-0x68E4(r2)`.  The base is the module descriptor's for this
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
 * The locals `l0`, `l1` and `l2` are in the frame of 176 bytes, above the
 * 112 bytes it starts with - the link area and the parameter area of the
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
 * * The arguments of `sub_636F30`.  The code hands it none, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r3`, `r6`, `r7` is its own.
 * * The arguments of `sub_637218`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8` is its own.
 * * The arguments of `sub_782CC0`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7` is its own.
 * * The arguments of `sub_785B04`.  The code hands it four, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_632F80_s0`, `struct sub_632F80_s1`,
 *   `struct sub_632F80_s2` stand for what a pointer points to: only the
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
 *   `bool` before the `if` reads it; the compiler then lays out the code
 *   the tests reach as the disc does, and `a && b` written in the `if`
 *   gives other bytes (docs/COMPILER.md, a condition held in a variable).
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
 * * The name.  `sub_632F80` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_632F80_s0;
struct sub_632F80_s1;
struct sub_632F80_s2;
struct sub_632F80_s0 {
    unsigned char f_0;
};
struct sub_632F80_s1 {
    char pad_0[0x4];
    unsigned int f_4;
    unsigned int f_8;
};
struct sub_632F80_s2 {
    unsigned int f_0;
};

extern "C" {
extern struct sub_632F80_s1 g_107225CC[];
extern struct sub_632F80_s2 g_10731E64[];
extern unsigned char sub_636F30(void);
extern void sub_637218(int);
extern char *sub_769FCC(unsigned int, unsigned int *);
extern void sub_782CC0(void *, unsigned int, unsigned char *);
extern char *sub_785B04(void *, unsigned int, unsigned char *, int);
}

extern "C" void sub_632F80(unsigned int p0, unsigned char p1)
{
    unsigned char l0;
    unsigned char l1;
    unsigned int l2;
    l2 = p0;
    char *r0 = sub_769FCC(g_107225CC->f_4, &l2);
    unsigned int v0 = g_10731E64->f_0;
    l1 = 0;
    struct sub_632F80_s0 *r1 =
        (struct sub_632F80_s0 *)(sub_785B04(r0, v0, &l1, 1));
    if (r1->f_0 != 0) {
        bool t0 = g_107225CC->f_8 != l2 || sub_636F30() == 0;
        if (t0) {
            l0 = 0;
            sub_782CC0(r0, v0, &l0);
        } else {
            if (r0 != 0) {
                sub_637218((unsigned char)p1);
            }
        }
    }
}
