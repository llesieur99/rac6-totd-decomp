/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with one test: it writes one field.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5B1F48`
 * Address  : 0x005B1F48
 * Extent   : 0x005B1F48 .. 0x005B1FD0 (136 bytes, 34 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A80E8, 0x008A80F4, 0x008A80F8 (disc),
 *            the slots of the three TOC entries it reads
 * Global   : `g_1067BEA0`, at 0x1067BEA0 (disc)
 * Global   : `g_1067BF3C`, at 0x1067BF3C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 136 bytes at
 *            0x005B1F48 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entries
 * at their slots and the TOC base at the disc's; the code is compared
 * with the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5B1F48.cpp
 *     disc: match: 136 bytes at 0x5B1F48, and its TOC entries at 0x8A80E8,
 *       0x8A80F4, 0x8A80F8
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it writes one field and returns
 * `(1 & 1)`; otherwise it returns `(0 & 1)`. It returns an
 * `unsigned int`.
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
 * The function reads three entries of the TOC, the first time with
 * `lwz r9,-0x7D68(r2)`; they do not follow each other.  The compiler
 * writes a file's entries in the order of their first use, so other
 * functions of the game's file read the entries between them first.  The
 * base is the module descriptor's for this function - one of the disc's
 * three - and the gate checks it; each slot is the base plus a
 * displacement of the code, the `Slots` line.  The gate compiles the file
 * to the compiler's assembly, gives each entry (`.tc32`) a section of its
 * own, and links each at the slot of the `Slots` line that holds its
 * value on the disc, one slot each; the SDK's linker computes the
 * displacements from the base, which it takes 0x8000 past the start of
 * the output's `.got`.  The bytes of the entries are compared too: an
 * entry that holds the address of a global is relocated to the global,
 * which the link places at its disc address; an entry that holds a
 * constant is the constant itself, so the literal of the source is
 * checked bit for bit.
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
 *   `struct sub_5B1F48_s0`, `struct sub_5B1F48_s1`,
 *   `struct sub_5B1F48_s2` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The name.  `sub_5B1F48` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5B1F48_s0;
struct sub_5B1F48_s1;
struct sub_5B1F48_s2;
struct sub_5B1F48_s0 {
    unsigned int f_0;
    char pad_4[0x4];
    unsigned int f_8;
};
struct sub_5B1F48_s1 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_5B1F48_s2 {
    char pad_0[0x56];
    unsigned short f_56;
    char pad_58[0x34];
    unsigned int f_8c;
};

extern "C" {
extern struct sub_5B1F48_s0 g_1067BEA0[];
extern struct sub_5B1F48_s1 g_1067BF3C[];
}

static inline struct sub_5B1F48_s2 *sub_5B1F48_get(int p0)
{
    if ((p0 & 0xFFF) != 0xFFF) {
        if (g_1067BEA0->f_8 > (p0 & 0xFFF)) {
            struct sub_5B1F48_s2 *o =
                *(struct sub_5B1F48_s2 *const *)((((p0 & 0xFFF) << 2)
                        + g_1067BEA0->f_0));
            if (o != 0) {
                if (o->f_8c == p0) {
                    return o;
                }
            }
        }
    }
    return 0;
}

extern "C" unsigned int sub_5B1F48(int p0, float f0)
{
    struct sub_5B1F48_s2 *o;
    if ((g_1067BF3C->f_14 & 0x10000) != 0) {
        if ((o = sub_5B1F48_get(p0)) != 0) {
            o->f_56 = (int)(f0 * 32767.0f);
            return (1 & 1);
        }
    }
    return (0 & 1);
}
