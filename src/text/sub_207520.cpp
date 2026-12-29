/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_207520`
 * Address  : 0x00207520
 * Extent   : 0x00207520 .. 0x002075BC (156 bytes, 39 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_13550`, at 0x00013550 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 156 bytes at
 *            0x00207520 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_207520.cpp
 *     disc: match: 156 bytes at 0x207520
 *
 * What the code does
 * ------------------
 * It calls `sub_137E0` and `sub_13550`. It tests `r1 != 0`: when it
 * holds, it does nothing more. It calls `sub_11070`.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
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
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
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
 * * The arguments of `sub_11070`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_207520_l1`, `struct sub_207520_s0`,
 *   `struct sub_207520_s1`, `struct sub_207520_s2` stand for what a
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
 * * The name.  `sub_207520` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_207520_l1 {
    unsigned int f_0;
    char pad_4[88];
    unsigned int f_5c;
    unsigned int f_60;
    unsigned int f_64;
    char pad_68[24];
};

struct sub_207520_s0;
struct sub_207520_s1;
struct sub_207520_s2;
struct sub_207520_s0 {
    char pad_0[0x1338];
    unsigned int f_1338;
};
struct sub_207520_s1 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_207520_s2 {
    char pad_0[0x64];
    struct sub_207520_s0 *f_64;
};

extern "C" {
extern void sub_11070(void *, void *);
extern char *sub_13550(unsigned int);
extern void sub_137E0(void *, int);
}

extern "C" void sub_207520(struct sub_207520_s2 *p0)
{
    char l0[16];
    struct sub_207520_l1 l1;
    struct sub_207520_s0 *v0 = p0->f_64;
    sub_137E0(&l1, 0x51);
    l1.f_5c = 0x12;
    unsigned int v1 = v0->f_1338;
    char *r1 = sub_13550(v1);
    if (r1 != 0) {
        l1.f_60 = (unsigned int)r1;
    }
    struct sub_207520_s1 *v2 = (struct sub_207520_s1 *)p0->f_64;
    unsigned int v3 = v2->f_14;
    l1.f_64 = 1;
    l1.f_0 = v3;
    sub_11070(l0, &l1);
}
