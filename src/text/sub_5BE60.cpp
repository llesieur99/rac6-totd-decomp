/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls a function through a pointer and
 * `sub_C6D68`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5BE60`
 * Address  : 0x0005BE60
 * Extent   : 0x0005BE60 .. 0x0005BF38 (216 bytes, 54 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_C6D68`, at 0x000C6D68 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x0088A470, 0x0088A478, 0x0088A47C (disc),
 *            the slots of the three TOC entries it reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 216 bytes at
 *            0x0005BE60 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entries at their slots and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5BE60.cpp
 *     disc: match: 216 bytes at 0x5BE60, and its TOC entries at 0x88A470,
 *       0x88A478, 0x88A47C
 *
 * What the code does
 * ------------------
 * It calls a function through a pointer and `sub_C6D68` and writes five
 * fields.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, the first time with
 * `lfs f12,-0x5AC0(r2)`; they do not follow each other.  The compiler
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5BE60_s0`, `struct sub_5BE60_s1`, `struct sub_5BE60_s2`,
 *   `struct sub_5BE60_s3`, `struct sub_5BE60_s4`, `struct sub_5BE60_s5`,
 *   `struct sub_5BE60_s6`, `struct sub_5BE60_s7` stand for what a pointer
 *   points to: only the fields the code reaches are written, at their
 *   offsets, named by them, with padding between them; the rest of the
 *   layout is unknown.  The code reaches the fields through the structure
 *   because the compiler then keeps each field's offset in the load or
 *   store that uses it, as the disc does; a byte pointer plus an offset
 *   makes it compute the address apart when the code reaches the same
 *   field twice.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_5BE60` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5BE60_s0;
struct sub_5BE60_s1;
struct sub_5BE60_s2;
struct sub_5BE60_s3;
struct sub_5BE60_s4;
struct sub_5BE60_s5;
struct sub_5BE60_s6;
struct sub_5BE60_s7;
struct sub_5BE60_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_5BE60_s1 {
    char pad_0[0x4];
    float f_4;
    float f_8;
};
struct sub_5BE60_s2 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_5BE60_s3 {
    char pad_0[0x24];
    char *f_24;
};
struct sub_5BE60_s4 {
    char pad_0[0x24];
    char *f_24;
};
struct sub_5BE60_s5 {
    struct sub_5BE60_s3 *f_0;
};
struct sub_5BE60_s6 {
    struct sub_5BE60_s4 *f_0;
};
struct sub_5BE60_s7 {
    char pad_0[0x10];
    struct sub_5BE60_s6 *f_10;
    char pad_14[0xC];
    float f_20;
    float f_24;
};

extern "C" {
extern struct sub_5BE60_s2 g_10731D00[];
extern float sub_C6D68(void *, int);
}

extern "C" void sub_5BE60(struct sub_5BE60_s7 *p0)
{
    struct sub_5BE60_s5 *v0 = (struct sub_5BE60_s5 *)p0->f_10;
    struct sub_5BE60_s3 *v1 = v0->f_0;
    char *v2 = v1->f_24;
    struct sub_5BE60_s1 *r0 =
        (struct sub_5BE60_s1 *)(((char * (*)(void *, int))v2)(v0, 0x6C));
    struct sub_5BE60_s6 *v3 = p0->f_10;
    p0->f_20 = ((r0->f_8 * -0.05f) + r0->f_4);
    struct sub_5BE60_s4 *v4 = v3->f_0;
    char *v5 = v4->f_24;
    char *r1 = ((char * (*)(void *, int))v5)(v3, 0xE3);
    float r2 = sub_C6D68(r1, 1);
    struct sub_5BE60_s0 *q0 = (struct sub_5BE60_s0 *)((char *)p0 + 0x14);
    p0->f_24 = (r2 / 3.5f);
    q0->f_0 = 0;
    q0->f_8 = 1;
    q0->f_4 = g_10731D00->f_b4;
}
