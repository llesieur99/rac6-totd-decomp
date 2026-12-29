/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with no tests: it writes seven fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_450CC0`
 * Address  : 0x00450CC0
 * Extent   : 0x00450CC0 .. 0x00450D0C (76 bytes, 19 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A5924 (disc), the TOC entry it reads
 * Global   : `g_100638B4`, at 0x100638B4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 76 bytes at
 *            0x00450CC0 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A5924.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_450CC0.cpp
 *     disc: match: 76 bytes at 0x450CC0, and its TOC entries at 0x8A5924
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
 * The function reads one entry of the TOC, the first time with
 * `lwz r11,0x5A04(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a global is
 * relocated to the global, which the link places at its disc address.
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
 * * The arrays.  The code adds a sign-extended index to a base and keeps
 *   a displacement in the access: the element of an array member, which
 *   GCC adds to its base in 64 bits, where a pointer plus an integer is
 *   summed on 32 bits and extended again (`clrldi`).
 *   `struct sub_450CC0_a0`, `struct sub_450CC0_a1` stand for what holds
 *   the array: GCC keeps the part of a member's offset that is a multiple
 *   of 16 with the index and the rest in the displacement, so the offsets
 *   are chosen to give the disc's split (docs/COMPILER.md, an element of
 *   an array member); the array's length, and the layout around it, are
 *   not known, and `[1]` is written.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_450CC0_s0`, `struct sub_450CC0_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_450CC0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_450CC0_a0 {
    unsigned int f_0;
    char pad_4[0xC];
};
struct sub_450CC0_a1 {
    char pad_0[0xC];
    struct sub_450CC0_a0 a[1];
};

struct sub_450CC0_s0;
struct sub_450CC0_s1;
struct sub_450CC0_s0 {
    char pad_0[0x28];
    unsigned long long f_28;
    unsigned int f_30;
    unsigned int f_34;
    unsigned int f_38;
    unsigned int f_3c;
    unsigned int f_40;
    unsigned char f_44;
};
struct sub_450CC0_s1 {
    char pad_0[0x48];
    unsigned long long f_48;
};

extern "C" {
extern struct sub_450CC0_a1 g_100638B4;
}

extern "C" void sub_450CC0(struct sub_450CC0_s0 *p0,
                           struct sub_450CC0_s1 *p1,
                           unsigned int p2,
                           unsigned int p3,
                           unsigned int p4,
                           unsigned int p5)
{
    unsigned long long v0 = p1->f_48;
    p0->f_28 = v0;
    p0->f_30 = p2;
    p0->f_34 = p3;
    unsigned int v1 = g_100638B4.a[p2].f_0;
    p0->f_44 = 0;
    p0->f_3c = p4;
    p0->f_40 = p5;
    p0->f_38 = (((v1 << p3) | (((v1 << p3) >> 4) & 0xF)) & 0xF);
}
