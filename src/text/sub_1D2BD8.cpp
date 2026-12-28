/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1D2BD8`
 * Address  : 0x001D2BD8
 * Extent   : 0x001D2BD8 .. 0x001D2D18 (320 bytes, 80 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_120B0`, at 0x000120B0 (disc)
 * Callee   : `sub_12180`, at 0x00012180 (disc)
 * Callee   : `sub_12F30`, at 0x00012F30 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_13F90`, at 0x00013F90 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00894FCC (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 320 bytes at
 *            0x001D2BD8 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x00894FCC.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1D2BD8.cpp
 *     disc: match: 320 bytes at 0x1D2BD8, and its TOC entries at 0x894FCC
 *
 * What the code does
 * ------------------
 * It calls `sub_12F30` and `sub_11190`. It tests `r1 != 0`: when it
 * holds, it calls `sub_12F30` and `sub_13310` and `sub_12180`; otherwise
 * it calls `sub_13F90` and tests again. It calls `sub_120B0`.
 *
 * The extent
 * ----------
 * A frame and six calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lfs f1,0x5094(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds a constant is the constant
 * itself, so the literal of the source is checked bit for bit.
 *
 * The frame
 * ---------
 * The locals `l0` and `l1` are in the frame of 192 bytes, above the 112
 * bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The arguments of `sub_120B0`.  The code hands it six, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9`, `r10` is its own.
 * * The arguments of `sub_12F30`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r5`, `r6`, `r7` is its own.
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
 *   `struct sub_1D2BD8_l1`, `struct sub_1D2BD8_s0`,
 *   `struct sub_1D2BD8_vec4` stand for what a pointer points to: only the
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_1D2BD8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1D2BD8_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_1D2BD8_l1 {
    struct sub_1D2BD8_vec4 f_0;
};

struct sub_1D2BD8_s0;
struct sub_1D2BD8_s0 {
    char pad_0[0x20];
    struct sub_1D2BD8_vec4 f_20;
};

extern "C" {
extern unsigned char sub_11190(void *);
extern void sub_120B0(void *,
                      struct sub_1D2BD8_vec4 *,
                      struct sub_1D2BD8_l1 *,
                      float,
                      int,
                      void *);
extern char *sub_12180(void *);
extern char *sub_12F30(void *);
extern struct sub_1D2BD8_vec4 sub_13310(void *);
extern unsigned char sub_13F90(void *,
                               int,
                               struct sub_1D2BD8_vec4 *,
                               struct sub_1D2BD8_l1 *,
                               int);
}

extern "C" void sub_1D2BD8(char *p0)
{
    struct sub_1D2BD8_vec4 l0;
    struct sub_1D2BD8_l1 l1;
    char *r0 = sub_12F30(p0);
    unsigned char r1 = sub_11190(r0);
    if (r1 != 0) {
        char *r2 = sub_12F30(p0);
        struct sub_1D2BD8_vec4 r3 = sub_13310(r2);
        l0 = r3;
        char *r4 = sub_12F30(p0);
        struct sub_1D2BD8_s0 *r5 = (struct sub_1D2BD8_s0 *)sub_12180(r4);
        l1.f_0 = r5->f_20;
    } else {
        char *q0 = p0 + 0xD8;
        unsigned char r7 = sub_13F90(q0, 4, &l0, &l1, 0);
        if (r7 == 0) {
            return;
        }
    }
    sub_120B0(p0, &l0, &l1, 0.0f, 2, (void *)(-1));
}
