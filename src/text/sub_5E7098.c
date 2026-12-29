/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x005E7098
 * Extent   : 0x005E7098 .. 0x005E71C0 (296 bytes, 74 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5EF210`, at 0x005EF210 (disc)
 * Callee   : `sub_5EF230`, at 0x005EF230 (disc)
 * Callee   : `sub_666C20`, at 0x00666C20 (disc)
 * Callee   : `sub_81E9B8`, at 0x0081E9B8 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A8B54, 0x008A8B68, 0x008A8B6C (disc),
 *            the slots of the three TOC entries it reads
 * Global   : `g_106EE894`, at 0x106EE894 (disc)
 * Global   : `g_106EE8B4`, at 0x106EE8B4 (disc)
 * Global   : `g_106EE8B8`, at 0x106EE8B8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 296 bytes at
 *            0x005E7098 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5E7098.c
 *     disc: match: 296 bytes at 0x5E7098, and its TOC entries at 0x8A8B54,
 *       0x8A8B68, 0x8A8B6C
 *
 * What the code does
 * ------------------
 * It calls `sub_81E9B8`. It tests `c0`: when it holds, it calls
 * `sub_81E9B8` and tests again.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, the first time with
 * `lwz r11,-0x72F4(r2)`; they do not follow each other.  The compiler
 * writes a file's entries in the order of their first use, so other
 * functions of the game's file read the entries between them first.  The
 * base is the module descriptor's for this function - one of the disc's
 * three - and the gate checks it; each slot is the base plus a
 * displacement of the code, the `Slots` line.  The gate compiles the file
 * to the compiler's assembly, gives each entry (`.tc32`) a section of its
 * own, and links each at the slot of the `Slots` line that holds its
 * value on the disc, one slot each; the SDK's linker computes the
 * displacements from the base, which it takes 0x8000 past the start of
 * the output's `.got`.  The bytes of the entries are compared too: an
 * entry that holds the address of a global is relocated to the global,
 * which the link places at its disc address.
 *
 * The frame
 * ---------
 * The locals `l0` and `l1` are in the frame of 240 bytes, above the 112
 * bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The language.  The file is in C, though the game's own files are C++
 *   where this function lies: the same statements in C++ give other
 *   bytes, and no C++ form that gives the disc's is known
 *   (docs/COMPILER.md, the language of the game's files).
 * * The arguments of `sub_5EF210`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7`, `r10` is its own.
 * * The arguments of `sub_666C20`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r8` is its own.
 * * The arguments of `sub_81E9B8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5E7098_l0`, `struct sub_5E7098_l1`,
 *   `struct sub_5E7098_s0`, `struct sub_5E7098_s3` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The tests in one value.  `c0` holds both conditions as one `_Bool`,
 *   which the compiler lays out as the disc does: the side that returns
 *   falls through with a copy of the epilogue of its own.  It lays out a
 *   C++ `if (a && f(a))` so too, and C's `&&` in the `if`, or the tests
 *   as two `if`s, otherwise (docs/COMPILER.md, a test and a call as one
 *   truth value).
 * * The globals.  Their types are not known: each is reached as bytes,
 *   and no structure is invented for any.  `g_` and the address on the
 *   disc make their aliases.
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
 * * The name.  `sub_5E7098` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5E7098_l0 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
    unsigned int f_10;
    unsigned int f_14;
    unsigned int f_18;
};
struct sub_5E7098_l1 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
    unsigned int f_10;
    unsigned int f_14;
    char pad_18[28];
};

struct sub_5E7098_s0;
struct sub_5E7098_s3;
struct sub_5E7098_s0 {
    unsigned int f_0;
    unsigned int f_4;
};
struct sub_5E7098_s3 {
    unsigned int f_0;
    unsigned int f_4;
};

extern char g_106EE894[];
extern unsigned int g_106EE8B4;
extern unsigned int g_106EE8B8;
extern void sub_5EF210(char *, unsigned int, unsigned int);
extern void sub_5EF230(char *, unsigned int, unsigned int);
extern void sub_666C20(struct sub_5E7098_l0 *, struct sub_5E7098_l1 *);
extern int sub_81E9B8(unsigned int);

void sub_5E7098(unsigned int p0,
                struct sub_5E7098_s3 *p1,
                unsigned int p2,
                unsigned int p3)
{
    struct sub_5E7098_l0 l0;
    struct sub_5E7098_l1 l1;
    _Bool c0 = p1 != 0 && sub_81E9B8(p1->f_0) != 0;
    if (c0) {
        struct sub_5E7098_s0 *q0 = (struct sub_5E7098_s0 *)((char *)p1 + 0x10);
        _Bool c1 = p1->f_4 != 0 && sub_81E9B8(q0->f_0) != 0 && q0->f_4 != 0;
        if (c1) {
            l0.f_4 = p2;
            l0.f_8 = p3;
            l0.f_c = p0;
            l0.f_10 = p0;
            l0.f_0 = -1;
            l0.f_14 = 0;
            l0.f_18 = p1;
            sub_666C20(&l0, &l1);
            g_106EE8B8 = l1.f_0;
            g_106EE8B4 = l1.f_c;
            sub_5EF210(g_106EE894, l1.f_14, l1.f_8);
            sub_5EF230(g_106EE894, l1.f_10, l1.f_4);
        }
    }
}
