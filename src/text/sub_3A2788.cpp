/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_2513F8`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_3A2788`
 * Address  : 0x003A2788
 * Extent   : 0x003A2788 .. 0x003A27E8 (96 bytes, 24 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_2513F8`, at 0x002513F8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A2F40 (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 96 bytes at
 *            0x003A2788 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A2F40.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entry at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_3A2788.cpp
 *     disc: match: 96 bytes at 0x3A2788, and its TOC entries at 0x8A2F40
 *
 * What the code does
 * ------------------
 * It calls `sub_2513F8` and passes it its first argument. It writes 0
 * into the 32-bit field at 0x24 of the object its first argument points
 * to; it writes a value computed from the float field at 0x34 of the
 * object pointed to by the pointer at 0x14 of its first argument into the
 * float field at 0x2C of the object its first argument points to; it
 * writes 0 into the byte at 0x35 of the object its first argument points
 * to; it writes 1 into the byte at 0x36 of the object its first argument
 * points to.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.  `sub_2513F8` is not a function of
 * the game but a TOC-adjusting stub the linker put between the functions:
 * the call goes through it, and the link step writes the TOC restore
 * after the call, as the disc has it (docs/ABI.md, the stub groups and
 * the import stubs).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lfs f0,0x3020(r2)`.  The base is the module descriptor's for this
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_3A2788_s0`, `struct sub_3A2788_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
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
 * * The name.  `sub_3A2788` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_3A2788_s0;
struct sub_3A2788_s1;
struct sub_3A2788_s0 {
    char pad_0[0x34];
    float f_34;
};
struct sub_3A2788_s1 {
    char pad_0[0x14];
    struct sub_3A2788_s0 *f_14;
    char pad_18[0xC];
    float f_24;
    char pad_28[0x4];
    float f_2c;
    char pad_30[0x5];
    unsigned char f_35;
    unsigned char f_36;
};

extern "C" {
extern void sub_2513F8(void *);
}

extern "C" void sub_3A2788(struct sub_3A2788_s1 *p0)
{
    sub_2513F8(p0);
    p0->f_24 = 0.0f;
    p0->f_35 = 0;
    struct sub_3A2788_s0 *v0 = p0->f_14;
    p0->f_2c = (v0->f_34 - 0.45f);
    p0->f_36 = 1;
}
