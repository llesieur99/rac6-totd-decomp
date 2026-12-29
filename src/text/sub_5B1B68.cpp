/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor with two tests: it returns a value it reads or computes.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5B1B68`
 * Address  : 0x005B1B68
 * Extent   : 0x005B1B68 .. 0x005B1BE0 (120 bytes, 30 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A80E8 (disc), the TOC entry it reads
 * Global   : `g_1067BEA0`, at 0x1067BEA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 120 bytes at
 *            0x005B1B68 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A80E8.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5B1B68.cpp
 *     disc: match: 120 bytes at 0x5B1B68, and its TOC entries at 0x8A80E8
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it returns `(0 & 1)`; otherwise it
 * tests again and returns `(1 & 1)`. It returns an `unsigned int`.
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
 * `lwz r9,-0x7D74(r2)`.  The base is the module descriptor's for this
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5B1B68_s0`, `struct sub_5B1B68_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The tests in one value.  `c0` holds the tests as one `bool`, which
 *   the compiler lays out as the disc does; the same tests written in the
 *   `if` give other bytes (docs/COMPILER.md, a test and a call as one
 *   truth value).
 * * The checks in one value.  `c0` holds the failures of the tests as one
 *   `bool`, and the code they fail into comes once, at the end, after a
 *   `goto`: the compiler then lays out the failure after the first test
 *   and each later test away from it, as the disc does.  The same tests
 *   written in the `if` give other bytes here (docs/COMPILER.md, checks
 *   that fail into one block).
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The name.  `sub_5B1B68` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5B1B68_s0;
struct sub_5B1B68_s1;
struct sub_5B1B68_s0 {
    unsigned int f_0;
    char pad_4[0x4];
    unsigned int f_8;
};
struct sub_5B1B68_s1 {
    char pad_0[0x5A];
    unsigned short f_5a;
    char pad_5c[0x8];
    unsigned int f_64;
    char pad_68[0x24];
    unsigned int f_8c;
};

extern "C" {
extern struct sub_5B1B68_s0 g_1067BEA0[];
}

extern "C" unsigned int sub_5B1B68(int p0)
{
    bool c0 =
        !((p0 & 0xFFF) != 0xFFF && g_1067BEA0->f_8 > (p0 & 0xFFF)
                && *(char *const *)((((p0 & 0xFFF) << 2)
                + g_1067BEA0->f_0)) != 0)
                || (*(struct sub_5B1B68_s1 *const *)((((p0 & 0xFFF) << 2)
                + g_1067BEA0->f_0)))->f_8c != p0;
    if (c0)
        goto e0;
    {
        if ((*(struct sub_5B1B68_s1 *const *)((((p0 & 0xFFF) << 2)
                + g_1067BEA0->f_0)))->f_5a == 4) {
            (*(struct sub_5B1B68_s1 *const *)((((p0 & 0xFFF) << 2)
                    + g_1067BEA0->f_0)))->f_64 =
                        ((*(struct sub_5B1B68_s1 *const *)((((p0 & 0xFFF)
                                << 2) + g_1067BEA0->f_0)))->f_64 | 1);
        }
        return (1 & 1);
    }
e0:
    return (0 & 1);
}
