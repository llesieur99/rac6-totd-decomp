/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_2513F8`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_461230`
 * Address  : 0x00461230
 * Extent   : 0x00461230 .. 0x004612F4 (196 bytes, 49 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_2513F8`, at 0x002513F8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A5E00, 0x008A5E04, 0x008A5E08, 0x008A5E0C (disc),
 *            the slots of the four TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 196 bytes at
 *            0x00461230 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_461230.cpp
 *     disc: match: 196 bytes at 0x461230, and its TOC entries at 0x8A5E00,
 *       0x8A5E04, 0x8A5E08, 0x8A5E0C
 *
 * What the code does
 * ------------------
 * It calls `sub_2513F8` and writes 15 fields.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.  `sub_2513F8` is not a function of the game but a TOC-adjusting
 * stub the linker put between the functions: the call goes through it,
 * and the link step writes the TOC restore after the call, as the disc
 * has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lfs f13,0x5EEC(r2)`; they follow each other, but the code first reads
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
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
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
 * * The record.  `struct sub_461230_ivec4` is 16 bytes aligned on 16 that
 *   the code copies whole: the compiler moves such a record in two
 *   registers that follow each other, two `ld` and then two `std`, as the
 *   disc does, where two doublewords copied apart take any two registers
 *   (docs/COMPILER.md, a record copied whole).  Its fields are not known:
 *   four `unsigned int` are written, and fields of four bytes or fewer
 *   give the same bytes.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_461230_s0`, `struct sub_461230_s1`,
 *   `struct sub_461230_vec4` stand for what a pointer points to: only the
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
 * * The name.  `sub_461230` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_461230_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_461230_ivec4 {
    unsigned int x;
    unsigned int y;
    unsigned int z;
    unsigned int w;
} __attribute__((aligned(16)));

struct sub_461230_s0;
struct sub_461230_s1;
struct sub_461230_s0 {
    char pad_0[0x10];
    struct sub_461230_ivec4 f_10;
    struct sub_461230_ivec4 f_20;
    struct sub_461230_vec4 f_30;
};
struct sub_461230_s1 {
    char pad_0[0x14];
    struct sub_461230_s0 *f_14;
    char pad_18[0x18];
    struct sub_461230_ivec4 f_30;
    struct sub_461230_vec4 f_40;
    struct sub_461230_ivec4 f_50;
    struct sub_461230_vec4 f_60;
    float f_70;
    float f_74;
    float f_78;
    float f_7c;
    float f_80;
    float f_84;
    float f_88;
    float f_8c;
    float f_90;
    float f_94;
    unsigned int f_98;
    float f_9c;
};

extern "C" {
extern void sub_2513F8(void *);
}

extern "C" void sub_461230(struct sub_461230_s1 *p0)
{
    sub_2513F8(p0);
    struct sub_461230_s0 *v0 = p0->f_14;
    p0->f_60 = p0->f_40 = v0->f_30;
    p0->f_30 = v0->f_10;
    p0->f_50 = v0->f_20;
    p0->f_74 = 10.0f;
    p0->f_7c = 20.0f;
    p0->f_78 = 0.25f;
    p0->f_70 = 0.0f;
    p0->f_8c = 0.0f;
    p0->f_90 = 0.0f;
    p0->f_88 = 0.0f;
    p0->f_80 = 0.0f;
    p0->f_84 = 0.0f;
    p0->f_94 = 0.0f;
    p0->f_98 = 0;
    p0->f_9c = -1.0f;
}
