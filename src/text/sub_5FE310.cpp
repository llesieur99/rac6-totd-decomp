/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf: it writes three fields and returns a value.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5FE310`
 * Address  : 0x005FE310
 * Extent   : 0x005FE310 .. 0x005FE33C (44 bytes, 11 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 44 bytes at
 *            0x005FE310 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5FE310.cpp
 *     disc: match: 44 bytes at 0x5FE310
 *
 * What the code does
 * ------------------
 * It copies the float field at 0x0 of the member 0x30 bytes into its
 * second argument to the float field at 0x0 of the object its first
 * argument points to; it copies the float field at 0x4 of the member 0x30
 * bytes into its second argument to the float field at 0x4 of the object
 * its first argument points to; it copies the float field at 0x8 of the
 * member 0x30 bytes into its second argument to the float field at 0x8 of
 * the object its first argument points to. It returns its first argument.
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5FE310_s0`, `struct sub_5FE310_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_5FE310` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5FE310_s0;
struct sub_5FE310_s1;
struct sub_5FE310_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_5FE310_s1 {
    float f_0;
    float f_4;
    float f_8;
};

extern "C" char *sub_5FE310(int n_p0, char *p1)
{
    struct sub_5FE310_s1 *p0 = (struct sub_5FE310_s1 *)n_p0;
    struct sub_5FE310_s0 *q0 = (struct sub_5FE310_s0 *)(p1 + 0x30);
    p0->f_0 = q0->f_0;
    p0->f_4 = q0->f_4;
    p0->f_8 = q0->f_8;
    return (char *)p0;
}
