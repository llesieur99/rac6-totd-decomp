/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls `sub_613300`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5E5DD8`
 * Address  : 0x005E5DD8
 * Extent   : 0x005E5DD8 .. 0x005E5E88 (176 bytes, 44 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_613300`, at 0x00613300 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A8AFC, 0x008A8B08, 0x008A8B0C, 0x008A8B10 (disc),
 *            the slots of the four TOC entries it reads
 * Global   : `g_106EE348`, at 0x106EE348 (disc)
 * Global   : `g_106EE35C`, at 0x106EE35C (disc)
 * Global   : `g_106EE35D`, at 0x106EE35D (disc)
 * Global   : `g_106EE368`, at 0x106EE368 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 176 bytes at
 *            0x005E5DD8 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5E5DD8.cpp
 *     disc: match: 176 bytes at 0x5E5DD8, and its TOC entries at 0x8A8AFC,
 *       0x8A8B08, 0x8A8B0C, 0x8A8B10
 *
 * What the code does
 * ------------------
 * It tests `g_106EE35C->f_0 != 0`: when it holds, it calls `sub_613300`
 * and moves its variable on; otherwise it tests again and moves its
 * variable on. It tests `x1 >= 0 && x1 < g_106EE368->f_490`: when it
 * holds, it writes one field and returns `1`; otherwise it returns `0`.
 * It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.  Its last 4 bytes are a `nop` the assembler writes, and the disc
 * has it before the next function: the compiler aligns on eight bytes a
 * label only a branch reaches (`.p2align 3`), the function's section
 * takes that alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lwz r9,-0x7354(r2)`; they do not follow each other.  The compiler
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
 * * The arguments of `sub_613300`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r9` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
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
 *   `struct sub_5E5DD8_s0`, `struct sub_5E5DD8_s1`,
 *   `struct sub_5E5DD8_s2`, `struct sub_5E5DD8_s3`,
 *   `struct sub_5E5DD8_s4` stand for what a pointer points to: only the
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_5E5DD8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5E5DD8_s0;
struct sub_5E5DD8_s1;
struct sub_5E5DD8_s2;
struct sub_5E5DD8_s3;
struct sub_5E5DD8_s4;
struct sub_5E5DD8_s0 {
    unsigned int f_0;
};
struct sub_5E5DD8_s1 {
    unsigned char f_0;
};
struct sub_5E5DD8_s2 {
    unsigned char f_0;
};
struct sub_5E5DD8_s3 {
    char pad_0[0x490];
    unsigned int f_490;
};
struct sub_5E5DD8_s4 {
    int f_0;
};

extern "C" {
extern struct sub_5E5DD8_s0 g_106EE348[];
extern struct sub_5E5DD8_s1 g_106EE35C[];
extern struct sub_5E5DD8_s2 g_106EE35D[];
extern struct sub_5E5DD8_s3 g_106EE368[];
extern int sub_613300(unsigned int, unsigned short);
}

extern "C" int sub_5E5DD8(unsigned short p0, struct sub_5E5DD8_s4 *p1)
{
    int x1;
    if (g_106EE35C->f_0 != 0) {
        int r0 = sub_613300(g_106EE348->f_0, (unsigned short)p0);
        x1 = r0;
    } else {
        x1 = (p0 & 0xFFFF);
        if (g_106EE35D->f_0 != 0) {
            return 0;
        }
    }
    if (x1 >= 0 && x1 < g_106EE368->f_490) {
        p1->f_0 = x1;
        return 1;
    } else {
        return 0;
    }
}
