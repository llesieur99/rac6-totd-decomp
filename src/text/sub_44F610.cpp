/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_44F610`
 * Address  : 0x0044F610
 * Extent   : 0x0044F610 .. 0x0044F728 (280 bytes, 70 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_253048`, at 0x00253048 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A58C8, 0x008A58F8 (disc),
 *            the slots of the two TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 280 bytes at
 *            0x0044F610 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_44F610.cpp
 *     disc: match: 280 bytes at 0x44F610, and its TOC entries at 0x8A58C8,
 *       0x8A58F8
 *
 * What the code does
 * ------------------
 * It tests `m_p1 != 0`: when it holds, it writes four fields; otherwise
 * it writes four fields. It tests `m_p1 != p0->f_77`: when it holds, it
 * tests again.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24F0E8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_252E28` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_253048` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lfs f13,0x59D8(r2)`; they do not follow each other.  The compiler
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
 * entry that holds a constant is the constant itself, so the literal of
 * the source is checked bit for bit.
 *
 * The frame
 * ---------
 * The locals `l0` and `l1` are in the frame of 288 bytes, above the 112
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
 * * The arguments of `sub_24F0E8`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7` is its own.
 * * The arguments of `sub_252E28`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r9` is its own.
 * * The arguments of `sub_253048`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r9` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_44F610_l0`, `struct sub_44F610_l1`,
 *   `struct sub_44F610_s0`, `struct sub_44F610_s1`,
 *   `struct sub_44F610_s2` stand for what a pointer points to: only the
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
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_44F610` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_44F610_l0 {
    unsigned int f_0;
    char pad_4[12];
};
struct sub_44F610_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
    char pad_7f[1];
};

struct sub_44F610_s0;
struct sub_44F610_s1;
struct sub_44F610_s2;
struct sub_44F610_s0 {
    char pad_0[0x140];
    float f_140;
    float f_144;
    float f_148;
    float f_14c;
};
struct sub_44F610_s1 {
    char pad_0[0x140];
    float f_140;
    float f_144;
    float f_148;
    float f_14c;
};
struct sub_44F610_s2 {
    char pad_0[0x14];
    struct sub_44F610_s1 *f_14;
    char pad_18[0x28];
    unsigned int f_40;
    char pad_44[0x33];
    bool f_77;
};

extern "C" {
extern void sub_24F0E8(struct sub_44F610_l0 *, void *);
extern void sub_252E28(void *, int);
extern void sub_253048(void *, int);
}

extern "C" void sub_44F610(struct sub_44F610_s2 *p0, unsigned int p1)
{
    int m_p1 = p1;
    struct sub_44F610_l0 l0;
    struct sub_44F610_l1 l1;
    if (m_p1 != 0) {
        struct sub_44F610_s0 *v0 = (struct sub_44F610_s0 *)p0->f_14;
        v0->f_14c = 1.0f;
        v0->f_148 = 0.8f;
        v0->f_144 = 0.8f;
        v0->f_140 = 1.0f;
    } else {
        struct sub_44F610_s1 *v1 = p0->f_14;
        v1->f_14c = 1.0f;
        v1->f_148 = 1.0f;
        v1->f_144 = 1.0f;
        v1->f_140 = 1.0f;
    }
    if (m_p1 != p0->f_77) {
        if (p0->f_77 == 0) {
            sub_252E28(&l1, 0x4A);
            l1.f_7e = 1;
            l1.f_64 = 1;
            l1.f_0 = (unsigned int)p0->f_14;
            sub_24F0E8(&l0, &l1);
            p0->f_77 = 1;
            p0->f_40 = l0.f_0;
        } else {
            char *q0 = (char *)p0 + 0x40;
            sub_253048(q0, 0);
            p0->f_77 = 0;
        }
    }
}
