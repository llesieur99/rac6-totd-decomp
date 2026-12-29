/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf: it writes three fields and returns a value.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5AAFA8`
 * Address  : 0x005AAFA8
 * Extent   : 0x005AAFA8 .. 0x005AAFE0 (56 bytes, 14 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A8050 (disc), the TOC entry it reads
 * Global   : `g_106766E8`, at 0x106766E8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 56 bytes at
 *            0x005AAFA8 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A8050.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5AAFA8.cpp
 *     disc: match: 56 bytes at 0x5AAFA8, and its TOC entries at 0x8A8050
 *
 * What the code does
 * ------------------
 * It copies the 32-bit field at 0xB8 of an object to the 32-bit field at
 * 0x0 of the object its third argument points to; it copies the 32-bit
 * field at 0x88 of an object to the 32-bit field at 0x0 of the object its
 * second argument points to; it copies the 32-bit field at 0xA8 of an
 * object to the 32-bit field at 0x0 of the object its fourth argument
 * points to. It returns 1.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends at the return,
 * and every byte of it is compared.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r12,-0x7E0C(r2)`.  The base is the module descriptor's for this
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
 * * The flag.  `-frename-registers` is the file's: the leaf's values sit
 *   in the registers the renaming pass gives them, and the same source
 *   without the flag fails (docs/COMPILER.md, the link register).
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
 *   `struct sub_5AAFA8_a0` stands for what holds the array: GCC keeps the
 *   part of a member's offset that is a multiple of 16 with the index and
 *   the rest in the displacement, so the offsets are chosen to give the
 *   disc's split (docs/COMPILER.md, an element of an array member); the
 *   array's length, and the layout around it, are not known, and `[1]` is
 *   written.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5AAFA8_s0`, `struct sub_5AAFA8_s1`,
 *   `struct sub_5AAFA8_s2` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_5AAFA8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5AAFA8_s0;
struct sub_5AAFA8_s1;
struct sub_5AAFA8_s2;
struct sub_5AAFA8_s0 {
    unsigned int f_0;
};
struct sub_5AAFA8_s1 {
    unsigned int f_0;
};
struct sub_5AAFA8_s2 {
    unsigned int f_0;
};

extern "C" {
extern char g_106766E8[];
}

struct sub_5AAFA8_a0 {
    char pad_0[0x88];
    unsigned int f_88;
    char pad_8c[0x1C];
    unsigned int f_a8;
    char pad_ac[0xC];
    unsigned int f_b8;
    char pad_bc[0x1C4];
};

extern "C" int sub_5AAFA8(int p0,
                          struct sub_5AAFA8_s0 *p1,
                          struct sub_5AAFA8_s1 *p2,
                          struct sub_5AAFA8_s2 *p3)
{
    p2->f_0 = ((struct sub_5AAFA8_a0 *)g_106766E8)[p0].f_b8;
    p1->f_0 = ((struct sub_5AAFA8_a0 *)g_106766E8)[p0].f_88;
    p3->f_0 = ((struct sub_5AAFA8_a0 *)g_106766E8)[p0].f_a8;
    return 1;
}
