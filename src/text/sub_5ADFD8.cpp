/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls `sub_81EDE8`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5ADFD8`
 * Address  : 0x005ADFD8
 * Extent   : 0x005ADFD8 .. 0x005AE058 (128 bytes, 32 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_81EDE8`, at 0x0081EDE8 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A80C8, 0x008A80D8 (disc),
 *            the slots of the two TOC entries it reads
 * Global   : `g_1067BE9C`, at 0x1067BE9C (disc)
 * Global   : `g_1067BF3C`, at 0x1067BF3C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 128 bytes at
 *            0x005ADFD8 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entries at their slots and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5ADFD8.cpp
 *     disc: match: 128 bytes at 0x5ADFD8, and its TOC entries at 0x8A80C8,
 *       0x8A80D8
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it calls `sub_81EDE8` and returns
 * `(1 & 1)`; otherwise it returns `(0 & 1)`. It returns an
 * `unsigned int`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lwz r9,-0x7D84(r2)`; they do not follow each other.  The compiler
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
 * which the link places at its disc address.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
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
 * * The arguments of `sub_81EDE8`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7`, `r8`, `r9`, `r10` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The arrays.  The code adds a sign-extended index to a base and keeps
 *   a displacement in the access: the element of an array member, which
 *   GCC adds to its base in 64 bits, where a pointer plus an integer is
 *   summed on 32 bits and extended again (`clrldi`).
 *   `struct sub_5ADFD8_a0` stands for what holds the array: GCC keeps the
 *   part of a member's offset that is a multiple of 16 with the index and
 *   the rest in the displacement, so the offsets are chosen to give the
 *   disc's split (docs/COMPILER.md, an element of an array member); the
 *   array's length, and the layout around it, are not known, and `[1]` is
 *   written.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5ADFD8_s0`, `struct sub_5ADFD8_s1` stand for what a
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
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_5ADFD8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5ADFD8_s0;
struct sub_5ADFD8_s1;
struct sub_5ADFD8_s0 {
    unsigned int f_0;
};
struct sub_5ADFD8_s1 {
    char pad_0[0x14];
    unsigned int f_14;
};

extern "C" {
extern struct sub_5ADFD8_s0 g_1067BE9C[];
extern struct sub_5ADFD8_s1 g_1067BF3C[];
extern void sub_81EDE8(void *, void *, int);
}

struct sub_5ADFD8_a0 {
    char pad_0[0x40];
    char f_40;
    char pad_41[0x6F];
};

extern "C" unsigned int sub_5ADFD8(unsigned int p0, int p1)
{
    if ((g_1067BF3C->f_14 & 0x10000) != 0 && p0 <= 0x3F) {
        sub_81EDE8((&((struct sub_5ADFD8_a0 *)(g_1067BE9C->f_0))[p0].f_40),
                   (void *)p1,
                   0xF);
        return (1 & 1);
    } else {
        return (0 & 1);
    }
}
