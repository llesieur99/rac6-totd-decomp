/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a loop and four tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5F0340`
 * Address  : 0x005F0340
 * Extent   : 0x005F0340 .. 0x005F0440 (256 bytes, 64 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5AC4F8`, at 0x005AC4F8 (disc)
 * Callee   : `sub_5AC5D8`, at 0x005AC5D8 (disc)
 * Callee   : `sub_7E5AA8`, at 0x007E5AA8 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A8C68, 0x008A8CC4, 0x008A8CC8 (disc),
 *            the slots of the three TOC entries it reads
 * Global   : `g_106EE900`, at 0x106EE900 (disc)
 * Global   : `g_106EF0D8`, at 0x106EF0D8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 256 bytes at
 *            0x005F0340 are reproduced, the linked TOC entries hold what
 *            the disc's hold at their slots and the linked strings are
 *            the disc's bytes at the addresses the entries hold.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5F0340.cpp
 *     disc: match: 256 bytes at 0x5F0340, and its TOC entries at 0x8A8C68,
 *       0x8A8CC4, 0x8A8CC8, and its strings at 0x10029290
 *
 * What the code does
 * ------------------
 * It tests `g_106EE900->f_6f14 == 0`: when it holds, it writes two fields
 * and returns `0`. It tests `p0 != 0`: when it holds, it tests again;
 * otherwise it tests again. It calls `sub_5AC5D8`. It runs rounds while
 * `sub_7E5AA8(g_106EF0D8) == 0` holds: each round, it calls `sub_5AC4F8`.
 * It writes three fields. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes the head of a loop and a label only a branch reaches
 * (`.p2align 3`), the function's section takes that alignment, and its
 * size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, the first time with
 * `lwz r30,-0x71F4(r2)`; they do not follow each other.  The compiler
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
 * which the link places at its disc address; an entry that holds the
 * address of a string is relocated to the literal of the source; the gate
 * gives each literal (what a label of `.rodata` opens) a section of its
 * own too, the link places it at the address the disc's entry at the slot
 * holds, and the gate compares its bytes with the disc's there.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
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
 * * The arguments of `sub_5AC4F8`.  The code hands it none, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5F0340_s0` stands for what a pointer points to: only the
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
 * * The loop.  Its form - `for` when it counts down the count register,
 *   `while` when its test comes first, `do` ... `while` when the first
 *   round runs at once - and the width and signedness of its test are the
 *   code's, and give the disc's layout of the blocks.  Its variables are
 *   the values a round hands to the next, named by their order (`x`); the
 *   authors may have walked the same values another way - an index rather
 *   than a pointer, a count kept apart - that gives the same bytes.
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The object handed over.  `g_106EF0D8` is declared as one object,
 *   whose address the code hands over: declared as an array of bytes, it
 *   gives other bytes in C++ (docs/COMPILER.md, an object's address
 *   handed over).
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_5F0340` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5F0340_s0;
struct sub_5F0340_s0 {
    char pad_0[0x6F14];
    unsigned int f_6f14;
    unsigned char f_6f18;
    unsigned char f_6f19;
};

extern "C" {
extern struct sub_5F0340_s0 g_106EE900[];
extern char g_106EF0D8;
extern void sub_5AC4F8(void);
extern void sub_5AC5D8(const char *, int);
extern unsigned char sub_7E5AA8(void *);
}

extern "C" int sub_5F0340(int p0)
{
    if (g_106EE900->f_6f14 == 0) {
        g_106EE900->f_6f18 = g_106EE900->f_6f14;
        g_106EE900->f_6f19 = g_106EE900->f_6f14;
        return 0;
    }
    if (p0 != 0) {
        if (g_106EE900->f_6f18 == 0) {
            return 0;
        }
    } else {
        if (g_106EE900->f_6f19 == 0) {
            return 0;
        }
    }
    sub_5AC5D8("fxvUpdate", 2);
    while (sub_7E5AA8(&g_106EF0D8) == 0) {
        sub_5AC4F8();
    }
    g_106EE900->f_6f14 = 0;
    g_106EE900->f_6f18 = 0;
    g_106EE900->f_6f19 = 0;
    return 1;
}
