/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with no tests: it writes seven fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_61C6A8`
 * Address  : 0x0061C6A8
 * Extent   : 0x0061C6A8 .. 0x0061C760 (184 bytes, 46 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A9338, 0x008A9340 (disc),
 *            the slots of the two TOC entries it reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 184 bytes at
 *            0x0061C6A8 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entries
 * at their slots and the TOC base at the disc's; the code is compared
 * with the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_61C6A8.cpp
 *     disc: match: 184 bytes at 0x61C6A8, and its TOC entries at 0x8A9338,
 *       0x8A9340
 *
 * What the code does
 * ------------------
 * It writes seven fields.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lwz r8,-0x6B1C(r2)`; they do not follow each other.  The compiler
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
 * which the link places at its disc address; an entry that holds a
 * constant is the constant itself, so the literal of the source is
 * checked bit for bit.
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
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The record.  `struct sub_61C6A8_ivec4` is 16 bytes aligned on 16 that
 *   the code copies whole: the compiler moves such a record in two
 *   registers that follow each other, two `ld` and then two `std`, as the
 *   disc does, where two doublewords copied apart take any two registers
 *   (docs/COMPILER.md, a record copied whole).  Its fields are not known:
 *   four `unsigned int` are written, and fields of four bytes or fewer
 *   give the same bytes.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_61C6A8_s0`, `struct sub_61C6A8_s1`,
 *   `struct sub_61C6A8_s2`, `struct sub_61C6A8_v0`,
 *   `struct sub_61C6A8_vec4` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_61C6A8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_61C6A8_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_61C6A8_vec4 sub_61C6A8_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_61C6A8_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_61C6A8_ivec4 {
    unsigned int x;
    unsigned int y;
    unsigned int z;
    unsigned int w;
} __attribute__((aligned(16)));

struct sub_61C6A8_v0 {
    char pad_0[0x10];
    struct sub_61C6A8_vec4 f_10;
};

struct sub_61C6A8_s0;
struct sub_61C6A8_s1;
struct sub_61C6A8_s2;
struct sub_61C6A8_s0 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    float f_c;
};
struct sub_61C6A8_s1 {
    char pad_0[0xA4];
    float f_a4;
};
struct sub_61C6A8_s2 {
    char pad_0[0x10];
    struct sub_61C6A8_vec4 f_10;
    struct sub_61C6A8_ivec4 f_20;
    char pad_30[0x10];
    unsigned char f_40;
};

extern "C" {
extern struct sub_61C6A8_s1 g_10731D00[];
}

extern "C" void sub_61C6A8(struct sub_61C6A8_s2 *p0, char *p1)
{
    struct sub_61C6A8_s0 *q0 = (struct sub_61C6A8_s0 *)((char *)p0 + 0x30);
    p0->f_10 =
        sub_61C6A8_vec4((g_10731D00->f_a4 * *(const float *)p1),
                        (g_10731D00->f_a4 * *(const float *)(p1 + 0x4)),
                        (g_10731D00->f_a4 * *(const float *)(p1 + 0x8)),
                        (g_10731D00->f_a4 * *(const float *)(p1 + 0xC)));
    p0->f_20 = *(struct sub_61C6A8_ivec4 const *)p1;
    q0->f_0 = 0;
    q0->f_4 = 0;
    q0->f_8 = 0;
    q0->f_c = 1.0f;
    p0->f_40 = 1;
}
