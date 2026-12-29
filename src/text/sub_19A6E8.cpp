/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_19A6E8`
 * Address  : 0x0019A6E8
 * Extent   : 0x0019A6E8 .. 0x0019A7F4 (268 bytes, 67 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_13350`, at 0x00013350 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00893E08, 0x00893E0C (disc),
 *            the slots of the two TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 268 bytes at
 *            0x0019A6E8 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_19A6E8.cpp
 *     disc: match: 268 bytes at 0x19A6E8, and its TOC entries at 0x893E08,
 *       0x893E0C
 *
 * What the code does
 * ------------------
 * It writes a value computed from the 64-bit field at 0x118 of the object
 * pointed to by the pointer at 0x14 of its first argument and the byte at
 * 0x3 of the object pointed to by the pointer at 0x6C of the object
 * pointed to by the pointer at 0x54 of the object pointed to by the
 * pointer at 0x14 of its first argument into the 64-bit field at 0x118 of
 * the object pointed to by the pointer at 0x14 of its first argument; it
 * writes a value computed from the 64-bit field at 0x118 of the object
 * pointed to by the pointer at 0x14 of its first argument and the byte at
 * 0x7 of the object pointed to by the pointer at 0x6C of the object
 * pointed to by the pointer at 0x54 of the object pointed to by the
 * pointer at 0x14 of its first argument into the 64-bit field at 0x118 of
 * the object pointed to by the pointer at 0x14 of its first argument. It
 * calls `sub_13350` and passes it ten arguments: the 32-bit field at 0x14
 * of its first argument; a value computed from the byte at 0x7 of the
 * object pointed to by the pointer at 0x6C of the object pointed to by
 * the pointer at 0x54 of the object pointed to by the pointer at 0x14 of
 * its first argument; the float constant 8.0; a value; a value computed
 * from the 64-bit field at 0x118 of the object pointed to by the pointer
 * at 0x14 of its first argument and the byte at 0x7 of the object pointed
 * to by the pointer at 0x6C of the object pointed to by the pointer at
 * 0x54 of the object pointed to by the pointer at 0x14 of its first
 * argument; 21; 25; -1; the float constant -1.0; and 0. It then calls
 * `sub_137E0` and passes it two arguments: the address of a local of its
 * frame and 16. It writes the 32-bit field at 0x14 of its first argument
 * into a local of its frame; it writes 2 into a local of its frame; it
 * writes 1 into a local of its frame. It then calls `sub_11070` and
 * passes it two arguments: the address of a local of its frame and the
 * address of a local of its frame.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lfs f2,0x3ED4(r2)`; they follow each other, but the code first reads
 * them in another order than the disc lays them.  The compiler writes a
 * file's entries in the order of their first use, so another function of
 * the game's file reads one of them first, or the compiler's order of
 * their first use is not the code's.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * each slot is the base plus a displacement of the code, the `Slots`
 * line.  The gate compiles the file to the compiler's assembly, gives
 * each entry (`.tc32`) a section of its own, and links each at the slot
 * of the `Slots` line that holds its value on the disc, one slot each;
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds a constant is the
 * constant itself, so the literal of the source is checked bit for bit.
 *
 * The frame
 * ---------
 * The locals `l0` and `l1` are in the frame of 336 bytes, above the 112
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
 * * The arguments of `sub_11070`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r9` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_19A6E8_l1`, `struct sub_19A6E8_s0`,
 *   `struct sub_19A6E8_s1`, `struct sub_19A6E8_s2`,
 *   `struct sub_19A6E8_s3`, `struct sub_19A6E8_s4`,
 *   `struct sub_19A6E8_s5`, `struct sub_19A6E8_s6`,
 *   `struct sub_19A6E8_vec4` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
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
 * * The name.  `sub_19A6E8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_19A6E8_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_19A6E8_vec4 sub_19A6E8_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_19A6E8_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_19A6E8_l1 {
    unsigned int f_0;
    char pad_4[88];
    unsigned int f_5c;
    char pad_60[4];
    unsigned int f_64;
    char pad_68[24];
};

struct sub_19A6E8_s0;
struct sub_19A6E8_s1;
struct sub_19A6E8_s2;
struct sub_19A6E8_s3;
struct sub_19A6E8_s4;
struct sub_19A6E8_s5;
struct sub_19A6E8_s6;
struct sub_19A6E8_s0 {
    char pad_0[0x3];
    unsigned char f_3;
};
struct sub_19A6E8_s1 {
    char pad_0[0x7];
    unsigned char f_7;
};
struct sub_19A6E8_s2 {
    char pad_0[0x6C];
    struct sub_19A6E8_s0 *f_6c;
};
struct sub_19A6E8_s3 {
    char pad_0[0x6C];
    struct sub_19A6E8_s1 *f_6c;
};
struct sub_19A6E8_s4 {
    char pad_0[0x54];
    struct sub_19A6E8_s2 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_19A6E8_s5 {
    char pad_0[0x54];
    struct sub_19A6E8_s3 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_19A6E8_s6 {
    char pad_0[0x14];
    struct sub_19A6E8_s5 *f_14;
};

extern "C" {
extern void sub_11070(void *, void *);
extern void sub_13350(unsigned int,
                      struct sub_19A6E8_vec4,
                      float,
                      int,
                      int,
                      int,
                      int,
                      int,
                      float,
                      int);
extern void sub_137E0(void *, int);
}

extern "C" void sub_19A6E8(struct sub_19A6E8_s6 *p0)
{
    char l0[16];
    struct sub_19A6E8_l1 l1;
    struct sub_19A6E8_s4 *v0 = (struct sub_19A6E8_s4 *)p0->f_14;
    struct sub_19A6E8_s2 *v1 = v0->f_54;
    struct sub_19A6E8_s0 *v2 = v1->f_6c;
    v0->f_118 = (v0->f_118 & (~((unsigned long long)1 << v2->f_3)));
    struct sub_19A6E8_s5 *v3 = p0->f_14;
    struct sub_19A6E8_s3 *v4 = v3->f_54;
    struct sub_19A6E8_s1 *v5 = v4->f_6c;
    v3->f_118 = (v3->f_118 | ((unsigned long long)1 << v5->f_7));
    sub_13350((unsigned int)p0->f_14,
              sub_19A6E8_vec4(0.0f, 0.0f, 0.0f, 0.0f),
              8.0f,
              0x15,
              0x19,
              -1,
              0,
              0,
              -1.0f,
              0);
    sub_137E0(&l1, 0x10);
    l1.f_64 = 1;
    l1.f_5c = 2;
    l1.f_0 = (unsigned int)p0->f_14;
    sub_11070(l0, &l1);
}
