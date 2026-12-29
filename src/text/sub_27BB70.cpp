/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf: it writes three fields and returns a structure.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_27BB70`
 * Address  : 0x0027BB70
 * Extent   : 0x0027BB70 .. 0x0027BBA0 (48 bytes, 12 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 48 bytes at
 *            0x0027BB70 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_27BB70.cpp
 *     disc: match: 48 bytes at 0x27BB70
 *
 * What the code does
 * ------------------
 * It writes a value computed from the float field at 0x0 of its first
 * argument and its first floating point argument into the float field at
 * 0x0 of the structure it returns; it writes a value computed from its
 * first floating point argument and the float field at 0x4 of its first
 * argument into the float field at 0x4 of the structure it returns; it
 * writes a value computed from its first floating point argument and the
 * float field at 0x8 of its first argument into the float field at 0x8 of
 * the structure it returns.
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
 *   this function lies (docs/COMPILER.md, the language of the game's
 *   files): the structure it returns has a constructor, which C does not
 *   have.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The returned structure.  The function returns `struct sub_27BB70_s0`:
 *   GCC passes the address the caller receives it at as a hidden first
 *   argument, in `r3` (docs/COMPILER.md, a structure returned in memory).
 *   It is returned as its constructor builds it from the values of its
 *   fields; in C++, a local whose fields are stored one by one, in their
 *   order, gives other bytes.  Its fields' types are those the code
 *   writes; its name, and what builds it, are not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_27BB70_s1` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The name.  `sub_27BB70` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_27BB70_s0;
struct sub_27BB70_s1;
struct sub_27BB70_s0 {
    float f_0;
    float f_4;
    float f_8;
    sub_27BB70_s0(float a_, float b_, float c_)
        : f_0(a_), f_4(b_), f_8(c_) {}
};
struct sub_27BB70_s1 {
    float f_0;
    float f_4;
    float f_8;
};

extern "C" struct sub_27BB70_s0 sub_27BB70(struct sub_27BB70_s1 *p1, float f0)
{
    float t0 = ((struct sub_27BB70_s1 *)p1)->f_0;
    return sub_27BB70_s0((t0 * f0),
                         (f0 * ((struct sub_27BB70_s1 *)p1)->f_4),
                         (f0 * ((struct sub_27BB70_s1 *)p1)->f_8));
}
