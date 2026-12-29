/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_432118` and `sub_4930C0`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_432500`
 * Address  : 0x00432500
 * Extent   : 0x00432500 .. 0x00432608 (264 bytes, 66 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_432118`, at 0x00432118 (disc)
 * Callee   : `sub_4930C0`, at 0x004930C0 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A50D4 (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 264 bytes at
 *            0x00432500 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A50D4.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_432500.cpp
 *     disc: match: 264 bytes at 0x432500, and its TOC entries at 0x8A50D4
 *
 * What the code does
 * ------------------
 * It calls `sub_432118` and `sub_4930C0` and writes three fields.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lfs f11,0x51B4(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds a constant is the constant
 * itself, so the literal of the source is checked bit for bit.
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
 * * The arguments of `sub_4930C0`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_432500_s0`, `struct sub_432500_s1`,
 *   `struct sub_432500_s2`, `struct sub_432500_v0`,
 *   `struct sub_432500_vec4` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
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
 * * The name.  `sub_432500` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_432500_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_432500_vec4 sub_432500_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_432500_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_432500_v0 {
    char pad_0[0x30];
    struct sub_432500_vec4 f_30;
};

struct sub_432500_s0;
struct sub_432500_s1;
struct sub_432500_s2;
struct sub_432500_s0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_432500_s1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_432500_s2 {
    char pad_0[0x14];
    char *f_14;
    char pad_18[0x18];
    struct sub_432500_vec4 f_30;
    char pad_40[0xC];
    unsigned int f_4c;
    unsigned int f_50;
};

extern "C" {
extern void sub_432118(void *);
extern unsigned int sub_4930C0(void *, int, int);
}

extern "C" void sub_432500(struct sub_432500_s2 *p0)
{
    sub_432118(p0);
    struct sub_432500_s0 *q0 = (struct sub_432500_s0 *)(p0->f_14 + 0x10);
    struct sub_432500_s1 *q1 = (struct sub_432500_s1 *)(p0->f_14 + 0x30);
    p0->f_30 =
        sub_432500_vec4(((q0->f_0 * -3.0f) + q1->f_0),
                        ((q0->f_4 * -3.0f) + q1->f_4),
                        ((q0->f_8 * -3.0f) + q1->f_8),
                        ((q0->f_c * -3.0f) + q1->f_c));
    unsigned int r1 = sub_4930C0(p0->f_14, 0x28, 0);
    p0->f_4c = r1;
    unsigned int r2 = sub_4930C0(p0->f_14, 0x29, 0);
    p0->f_50 = r2;
}
