/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An initialiser: it writes 15 fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5E28D0`
 * Address  : 0x005E28D0
 * Extent   : 0x005E28D0 .. 0x005E297C (172 bytes, 43 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A8A20 (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 172 bytes at
 *            0x005E28D0 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A8A20.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5E28D0.cpp
 *     disc: match: 172 bytes at 0x5E28D0, and its TOC entries at 0x8A8A20
 *
 * What the code does
 * ------------------
 * It writes 15 fields, at offsets from 0x0 to 0x34 of two objects.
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
 * `lfs f13,-0x743C(r2)`.  The base is the module descriptor's for this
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
 * * The name.  `sub_5E28D0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" void sub_5E28D0(char *p0,
                           char *p1,
                           char *p2,
                           unsigned int p3,
                           char *p4)
{
    *(float *)((*(char *const *)p0)) = *(const float *)p1;
    *(float *)((*(char *const *)p0) + 0x4) = *(const float *)(p1 + 0x4);
    *(float *)((*(char *const *)p0) + 0x8) = *(const float *)(p1 + 0x8);
    *(float *)((*(char *const *)p0) + 0xC) = 1.0f;
    *(unsigned int *)((*(char *const *)p0) + 0x10) = p3;
    *(float *)((*(char *const *)p0) + 0x14) = *(const float *)p4;
    *(float *)((*(char *const *)p0) + 0x18) = *(const float *)(p4 + 0x4);
    *(float *)((*(char *const *)p0) + 0x1C) = *(const float *)p2;
    *(float *)((*(char *const *)p0) + 0x20) = *(const float *)(p2 + 0x4);
    *(float *)((*(char *const *)p0) + 0x24) = *(const float *)(p2 + 0x8);
    *(float *)((*(char *const *)p0) + 0x28) = 1.0f;
    *(unsigned int *)((*(char *const *)p0) + 0x2C) = p3;
    *(float *)((*(char *const *)p0) + 0x30) = *(const float *)(p4 + 0x8);
    *(float *)((*(char *const *)p0) + 0x34) = *(const float *)(p4 + 0xC);
    *(unsigned int *)p0 = (unsigned int)(*(char *const *)p0 + 0x38);
}
