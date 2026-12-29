/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf: it writes four fields and returns a structure.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00612FB8
 * Extent   : 0x00612FB8 .. 0x006130C8 (272 bytes, 68 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A9150, 0x008A9154, 0x008A9158, 0x008A915C,
 *            0x008A9160, 0x008A9164 (disc),
 *            the slots of the six TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 272 bytes at
 *            0x00612FB8 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entries
 * at their slots and the TOC base at the disc's; the code is compared
 * with the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_612FB8.c
 *     disc: match: 272 bytes at 0x612FB8, and its TOC entries at 0x8A9150,
 *       0x8A9154, 0x8A9158, 0x8A915C, 0x8A9160, 0x8A9164
 *
 * What the code does
 * ------------------
 * It writes a value computed from its first floating point argument, the
 * float field at 0x0 of its fourth argument, the float field at 0x0 of
 * its third argument, the float field at 0x0 of its first argument and
 * the float field at 0x0 of its second argument into the float field at
 * 0x0 of the structure it returns; it writes a value computed from its
 * first floating point argument, the float field at 0x4 of its fourth
 * argument, the float field at 0x4 of its third argument, the float field
 * at 0x4 of its first argument and the float field at 0x4 of its second
 * argument into the float field at 0x4 of the structure it returns; it
 * writes a value computed from its first floating point argument, the
 * float field at 0x8 of its fourth argument, the float field at 0x8 of
 * its third argument, the float field at 0x8 of its first argument and
 * the float field at 0x8 of its second argument into the float field at
 * 0x8 of the structure it returns; it copies the float field at 0xC of
 * its first argument to the float field at 0xC of the structure it
 * returns.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends at the return,
 * and every byte of it is compared.
 *
 * The TOC
 * -------
 * The function reads six entries of the TOC, the first time with
 * `lfs f9,-0x6D04(r2)`; they follow each other, but the code first reads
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
 * * The language.  The file is in C, though the game's own files are C++
 *   where this function lies: the same statements in C++ give other
 *   bytes, and no C++ form that gives the disc's is known
 *   (docs/COMPILER.md, the language of the game's files).
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The returned structure.  The function returns
 *   `struct sub_612FB8_vec4`: GCC passes the address the caller receives
 *   it at as a hidden first argument, in `r3`, and gives that place to
 *   the local every `return` names.  It extends the address first and
 *   copies it back last, as the disc does; it extends one the function
 *   takes and returns last (docs/COMPILER.md, a structure returned in
 *   memory).  Its fields' types are those the code writes; its name is
 *   not known.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_612FB8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_612FB8_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_612FB8_vec4 sub_612FB8(char *p1,
                                  char *p2,
                                  char *p3,
                                  char *p4,
                                  float f0)
{
    struct sub_612FB8_vec4 out;
    out.w = *(const float *)(p1 + 0xC);
    out.y = (((((f0 * (f0 * f0)) * 0.5f) + ((f0 * f0) * -0.5f)) * *(const
        float *)(p4 + 0x4)) + ((((f0 * 0.5f) + (((f0 * (f0 * f0)) * -1.5f) + ((
        f0 * f0) + (f0 * f0)))) * *(const float *)(p3 + 0x4)) + ((((f0 *
        -0.5f) + (((f0 * (f0 * f0)) * -0.5f) + (f0 * f0))) * *(const float *)(
        p1 + 0x4)) + (((((f0 * (f0 * f0)) * 1.5f) + ((f0 * f0) * -2.5f)) +
        1.0f) * *(const float *)(p2 + 0x4)))));
    out.z = (((((f0 * (f0 * f0)) * 0.5f) + ((f0 * f0) * -0.5f)) * *(const
        float *)(p4 + 0x8)) + ((((f0 * 0.5f) + (((f0 * (f0 * f0)) * -1.5f) + ((
        f0 * f0) + (f0 * f0)))) * *(const float *)(p3 + 0x8)) + ((((f0 *
        -0.5f) + (((f0 * (f0 * f0)) * -0.5f) + (f0 * f0))) * *(const float *)(
        p1 + 0x8)) + (((((f0 * (f0 * f0)) * 1.5f) + ((f0 * f0) * -2.5f)) +
        1.0f) * *(const float *)(p2 + 0x8)))));
    out.x = (((((f0 * (f0 * f0)) * 0.5f) + ((f0 * f0) * -0.5f)) * *(const
        float *)p4) + ((((f0 * 0.5f) + (((f0 * (f0 * f0)) * -1.5f) + ((f0 *
        f0) + (f0 * f0)))) * *(const float *)p3) + ((((f0 * -0.5f) + (((f0 * (
        f0 * f0)) * -0.5f) + (f0 * f0))) * *(const float *)p1) + (((((f0 * (f0
        * f0)) * 1.5f) + ((f0 * f0) * -2.5f)) + 1.0f) * *(const float *)p2))));
    return out;
}
