/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An initialiser: it writes 24 fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_48FFB0`
 * Address  : 0x0048FFB0
 * Extent   : 0x0048FFB0 .. 0x00490034 (132 bytes, 33 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A6AD8, 0x008A6ADC, 0x008A6AE4 (disc),
 *            the slots of the three TOC entries it reads
 * Function : `sub_48F410`, at 0x0048F410 (disc), its descriptor at 0x00875928
 * Function : `sub_48F418`, at 0x0048F418 (disc), its descriptor at 0x00875930
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 132 bytes at
 *            0x0048FFB0 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entries
 * at their slots and the TOC base at the disc's; the code is compared
 * with the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_48FFB0.cpp
 *     disc: match: 132 bytes at 0x48FFB0, and its TOC entries at 0x8A6AD8,
 *       0x8A6ADC, 0x8A6AE4
 *
 * What the code does
 * ------------------
 * It writes 24 fields, at offsets from 0x0 to 0x68 of the object its
 * first argument points to.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends at the return,
 * and every byte of it is compared.
 *
 * The TOC ------- The function reads three entries of the TOC, the first
 * time with `lfs f0,0x6BC4(r2)`; they do not follow each other.  The
 * compiler writes a file's entries in the order of their first use, so
 * other functions of the game's file read the entries between them first.
 * The base is the module descriptor's for this function - one of the
 * disc's three - and the gate checks it; each slot is the base plus a
 * displacement of the code, the `Slots` line.  The gate compiles the file
 * to the compiler's assembly, gives each entry (`.tc32`) a section of its
 * own, and links each at the slot of the `Slots` line that holds its
 * value on the disc, one slot each; the SDK's linker computes the
 * displacements from the base, which it takes 0x8000 past the start of
 * the output's `.got`.  The bytes of the entries are compared too: an
 * entry that holds a constant is the constant itself, so the literal of
 * the source is checked bit for bit; an entry that holds the address of a
 * function holds its descriptor's - the function's name - and the link
 * places the name at the descriptor the disc has for it, the `Function`
 * line; the gate checks that this descriptor's first word is the
 * function's code and its second a TOC base.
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
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_48FFB0_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The functions whose address the code takes.  Their types are not
 *   known: `void (void)` is written, and the address of a function is the
 *   same whatever its type.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_48FFB0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_48FFB0_s0;
struct sub_48FFB0_s0 {
    unsigned int f_0;
    float f_4;
    unsigned int f_8;
    char pad_c[0x8];
    unsigned int f_14;
    float f_18;
    float f_1c;
    unsigned int f_20;
    unsigned int f_24;
    float f_28;
    float f_2c;
    float f_30;
    float f_34;
    float f_38;
    float f_3c;
    float f_40;
    float f_44;
    float f_48;
    unsigned int f_4c;
    float f_50;
    float f_54;
    unsigned int f_58;
    float f_5c;
    char pad_60[0x4];
    unsigned int f_64;
    unsigned int f_68;
};

extern "C" {
extern void sub_48F410(void);
extern void sub_48F418(void);
}

extern "C" void sub_48FFB0(struct sub_48FFB0_s0 *p0, unsigned int p1)
{
    p0->f_14 = -1;
    p0->f_58 = 0x2FFFF;
    p0->f_4c = p1;
    p0->f_8 = 0;
    p0->f_20 = 0;
    p0->f_4 = 0.0f;
    p0->f_18 = 0.0f;
    p0->f_1c = 0.0f;
    p0->f_38 = 0.0f;
    p0->f_3c = 0.0f;
    p0->f_40 = 0.0f;
    p0->f_44 = 0.0f;
    p0->f_64 = (unsigned int)sub_48F410;
    p0->f_48 = 0.0f;
    p0->f_68 = (unsigned int)sub_48F418;
    p0->f_54 = 0.0f;
    p0->f_0 = (unsigned int)p0;
    p0->f_24 = (unsigned int)p0;
    p0->f_50 = 0.0f;
    p0->f_28 = 0.0f;
    p0->f_2c = 0.0f;
    p0->f_30 = 0.0f;
    p0->f_5c = 0.5f;
    p0->f_34 = 0.0f;
}
