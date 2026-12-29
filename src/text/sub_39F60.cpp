/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a loop: it calls twelve functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_39F60`
 * Address  : 0x00039F60
 * Extent   : 0x00039F60 .. 0x0003A030 (208 bytes, 52 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_105E0`, at 0x000105E0 (disc)
 * Callee   : `sub_10E50`, at 0x00010E50 (disc)
 * Callee   : `sub_115F0`, at 0x000115F0 (disc)
 * Callee   : `sub_116E0`, at 0x000116E0 (disc)
 * Callee   : `sub_11910`, at 0x00011910 (disc)
 * Callee   : `sub_119C0`, at 0x000119C0 (disc)
 * Callee   : `sub_134B0`, at 0x000134B0 (disc)
 * Callee   : `sub_137D0`, at 0x000137D0 (disc)
 * Callee   : `sub_13940`, at 0x00013940 (disc)
 * Callee   : `sub_13C50`, at 0x00013C50 (disc)
 * Callee   : `sub_13FE0`, at 0x00013FE0 (disc)
 * Callee   : `sub_14070`, at 0x00014070 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00889E04, 0x00889E14 (disc),
 *            the slots of the two TOC entries it reads
 * Global   : `g_101AFD88`, at 0x101AFD88 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 208 bytes at
 *            0x00039F60 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_39F60.cpp
 *     disc: match: 208 bytes at 0x39F60, and its TOC entries at 0x889E04,
 *       0x889E14
 *
 * What the code does
 * ------------------
 * It calls `sub_137D0` and `sub_13FE0`. It runs rounds while
 * `sub_115F0(l0) != 0` holds: each round, it calls `sub_10E50` and
 * `sub_134B0` and `sub_14070`. It calls `sub_11910` and `sub_105E0` and
 * `sub_13940` and `sub_119C0` and `sub_116E0` and `sub_13C50`.
 *
 * The extent
 * ----------
 * A frame and twelve calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lwz r29,-0x6124(r2)`; they do not follow each other.  The compiler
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
 * The local `l0` is in the frame of 160 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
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
 * * The arguments of `sub_10E50`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The arguments of `sub_119C0`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_39F60_s0`, `struct sub_39F60_s1` stand for what a pointer
 *   points to: only the fields the code reaches are written, at their
 *   offsets, named by them, with padding between them; the rest of the
 *   layout is unknown.  The code reaches the fields through the structure
 *   because the compiler then keeps each field's offset in the load or
 *   store that uses it, as the disc does; a byte pointer plus an offset
 *   makes it compute the address apart when the code reaches the same
 *   field twice.
 * * The loop.  Its form - `for` when it counts down the count register,
 *   `while` when its test comes first, `do` ... `while` when the first
 *   round runs at once - and the width and signedness of its test are the
 *   code's, and give the disc's layout of the blocks.  Its variables are
 *   the values a round hands to the next, named by their order (`x`); the
 *   authors may have walked the same values another way - an index rather
 *   than a pointer, a count kept apart - that gives the same bytes.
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
 * * The name.  `sub_39F60` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_39F60_s0;
struct sub_39F60_s1;
struct sub_39F60_s0 {
    unsigned int f_0;
};
struct sub_39F60_s1 {
    char pad_0[0x14];
    float f_14;
};

extern "C" {
extern struct sub_39F60_s0 g_101AFD88[];
extern struct sub_39F60_s1 g_10731D00[];
extern void sub_105E0(float);
extern char *sub_10E50(void *);
extern unsigned char sub_115F0(void *);
extern void sub_116E0(void);
extern void sub_11910(float);
extern void sub_119C0(unsigned int);
extern void sub_134B0(void *);
extern void sub_137D0(void);
extern void sub_13940(void);
extern void sub_13C50(void);
extern void sub_13FE0(void *);
extern void sub_14070(void *);
}

extern "C" void sub_39F60(void)
{
    char l0[16];
    sub_137D0();
    sub_13FE0(l0);
    while (sub_115F0(l0) != 0) {
        char *r9 = sub_10E50(l0);
        char *q0 = r9 + 0x1380;
        sub_134B0(q0);
        sub_14070(l0);
    }
    sub_11910(g_10731D00->f_14);
    sub_105E0(g_10731D00->f_14);
    sub_13940();
    sub_119C0(g_101AFD88->f_0);
    sub_116E0();
    sub_13C50();
}
