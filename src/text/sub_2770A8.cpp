/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf: it writes four fields and returns a structure.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_2770A8`
 * Address  : 0x002770A8
 * Extent   : 0x002770A8 .. 0x002770D4 (44 bytes, 11 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 44 bytes at
 *            0x002770A8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_2770A8.cpp
 *     disc: match: 44 bytes at 0x2770A8
 *
 * What the code does
 * ------------------
 * It copies the float field at 0x0 of its first argument to the float
 * field at 0x0 of the structure it returns; it copies the float field at
 * 0x4 of its first argument to the float field at 0x4 of the structure it
 * returns; it copies the float field at 0x8 of its first argument to the
 * float field at 0x8 of the structure it returns; it writes 0 into the
 * 32-bit field at 0xC of the structure it returns.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends at the return,
 * and every byte of it is compared.
 *
 * What is still a hypothesis
 * --------------------------
 * * The language.  The file is C++, as the game's own files are where
 *   this function lies (docs/COMPILER.md, the language of the game's
 *   files), and the code shows it: the same statements in C, with the
 *   same flags, give other bytes.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The returned structure.  The function returns
 *   `struct sub_2770A8_vec4`: GCC passes the address the caller receives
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_2770A8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_2770A8_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

extern "C" struct sub_2770A8_vec4 sub_2770A8(char *p1)
{
    struct sub_2770A8_vec4 out;
    float v0 = *(const float *)p1;
    float v1 = *(const float *)(p1 + 0x4);
    float v2 = *(const float *)(p1 + 0x8);
    out.x = v0;
    out.y = v1;
    out.z = v2;
    out.w = 0;
    return out;
}
