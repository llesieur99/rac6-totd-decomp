/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls `sub_7B350` and `sub_13490`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_7EB48`
 * Address  : 0x0007EB48
 * Extent   : 0x0007EB48 .. 0x0007EBF0 (168 bytes, 42 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_13490`, at 0x00013490 (disc)
 * Callee   : `sub_7B350`, at 0x0007B350 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x0088B200 (disc), the first of the two TOC entries it reads
 * Global   : `g_1036BA44`, at 0x1036BA44 (disc)
 * Global   : `g_1036BC0C`, at 0x1036BC0C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 168 bytes at
 *            0x0007EB48 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x0088B200.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7EB48.cpp
 *     disc: match: 168 bytes at 0x7EB48, and its TOC entries at 0x88B200
 *
 * What the code does
 * ------------------
 * It calls `sub_7B350`. It tests
 * `r0->f_58 == 0 && (g_1036BC0C->f_0 - 0x7) > 2`: when it holds, it calls
 * `sub_13490` and tests again; otherwise it returns `1`. It returns an
 * `int`.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r9,-0x4D38(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The arguments of `sub_13490`.  The code hands it none, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r9` is its own.
 * * The language.  The file is C++, where a comparison is a `bool`: the
 *   compiler computes it in a register, without a branch, then converts
 *   it.  The same statements in C fail, for a comparison is an `int`
 *   there; a conversion to `_Bool` written in C may give the same bytes
 *   (docs/COMPILER.md, a comparison used as a value).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_7EB48_s0`, `struct sub_7EB48_s1`, `struct sub_7EB48_s2`
 *   stand for what a pointer points to: only the fields the code reaches
 *   are written, at their offsets, named by them, with padding between
 *   them; the rest of the layout is unknown.  The code reaches the fields
 *   through the structure because the compiler then keeps each field's
 *   offset in the load or store that uses it, as the disc does; a byte
 *   pointer plus an offset makes it compute the address apart when the
 *   code reaches the same field twice.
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
 * * The name.  `sub_7EB48` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_7EB48_s0;
struct sub_7EB48_s1;
struct sub_7EB48_s2;
struct sub_7EB48_s0 {
    char pad_0[0x58];
    unsigned int f_58;
};
struct sub_7EB48_s1 {
    char pad_0[0x20];
    unsigned int f_20;
};
struct sub_7EB48_s2 {
    unsigned int f_0;
};

extern "C" {
extern struct sub_7EB48_s1 g_1036BA44[];
extern struct sub_7EB48_s2 g_1036BC0C[];
extern unsigned char sub_13490(void);
extern char *sub_7B350(void);
}

extern "C" int sub_7EB48(void)
{
    struct sub_7EB48_s0 *r0 = (struct sub_7EB48_s0 *)sub_7B350();
    if (r0->f_58 == 0 && (g_1036BC0C->f_0 - 0x7) > 2) {
        unsigned char r1 = sub_13490();
        if (r1 != 0) {
            if (g_1036BA44->f_20 != 7) {
                return (g_1036BA44->f_20 == 9);
            } else {
                return 1;
            }
        } else {
            return 0;
        }
    } else {
        return 1;
    }
}
