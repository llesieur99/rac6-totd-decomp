/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter: it writes four fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5A1878`
 * Address  : 0x005A1878
 * Extent   : 0x005A1878 .. 0x005A18D0 (88 bytes, 22 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 88 bytes at
 *            0x005A1878 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5A1878.cpp
 *     disc: match: 88 bytes at 0x5A1878
 *
 * What the code does
 * ------------------
 * It writes a value computed from the float field at 0x0 of its third
 * argument, its first floating point argument, the float field at 0xC of
 * its second argument, the float field at 0xC of its third argument, the
 * float field at 0x8 of its second argument, the float field at 0x8 of
 * its third argument, the float field at 0x0 of its second argument, the
 * float field at 0x4 of its second argument and the float field at 0x4 of
 * its third argument into the float field at 0x0 of the object its first
 * argument points to; it writes a value computed from the float field at
 * 0x4 of its third argument, its first floating point argument, the float
 * field at 0xC of its second argument, the float field at 0xC of its
 * third argument, the float field at 0x8 of its second argument, the
 * float field at 0x8 of its third argument, the float field at 0x0 of its
 * second argument, the float field at 0x0 of its third argument and the
 * float field at 0x4 of its second argument into the float field at 0x4
 * of the object its first argument points to; it writes a value computed
 * from the float field at 0x8 of its third argument, its first floating
 * point argument, the float field at 0xC of its second argument, the
 * float field at 0xC of its third argument, the float field at 0x8 of its
 * second argument, the float field at 0x0 of its second argument, the
 * float field at 0x0 of its third argument, the float field at 0x4 of its
 * second argument and the float field at 0x4 of its third argument into
 * the float field at 0x8 of the object its first argument points to; it
 * writes a value computed from the float field at 0xC of its third
 * argument, its first floating point argument, the float field at 0xC of
 * its second argument, the float field at 0x8 of its second argument, the
 * float field at 0x8 of its third argument, the float field at 0x0 of its
 * second argument, the float field at 0x0 of its third argument, the
 * float field at 0x4 of its second argument and the float field at 0x4 of
 * its third argument into the float field at 0xC of the object its first
 * argument points to.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends at the return,
 * and every byte of it is compared.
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
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_5A1878` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" void sub_5A1878(char *p0, char *p1, char *p2, float f0)
{
    float v0 = *(const float *)(p1 + 0x4);
    float v1 = *(const float *)(p2 + 0x4);
    float v2 = *(const float *)p1;
    float v3 = *(const float *)p2;
    float v4 = *(const float *)(p1 + 0x8);
    float v5 = *(const float *)(p2 + 0x8);
    float v6 = *(const float *)(p1 + 0xC);
    float v7 = *(const float *)(p2 + 0xC);
    *(float *)p0 =
        ((v3 * (f0 - ((v6 * v7) + ((v4 * v5) + ((v2 * v3) + (v0 * v1))))))
                + v2);
    *(float *)(p0 + 0x4) =
        ((v1 * (f0 - ((v6 * v7) + ((v4 * v5) + ((v2 * v3) + (v0 * v1))))))
                + v0);
    *(float *)(p0 + 0x8) =
        ((v5 * (f0 - ((v6 * v7) + ((v4 * v5) + ((v2 * v3) + (v0 * v1))))))
                + v4);
    *(float *)(p0 + 0xC) =
        ((v7 * (f0 - ((v6 * v7) + ((v4 * v5) + ((v2 * v3) + (v0 * v1))))))
                + v6);
}
