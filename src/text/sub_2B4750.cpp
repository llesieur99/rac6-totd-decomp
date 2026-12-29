/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls seven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_2B4750`
 * Address  : 0x002B4750
 * Extent   : 0x002B4750 .. 0x002B4918 (456 bytes, 114 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_251408`, at 0x00251408 (disc)
 * Callee   : `sub_251C78`, at 0x00251C78 (disc)
 * Callee   : `sub_2520F8`, at 0x002520F8 (disc)
 * Callee   : `sub_252828`, at 0x00252828 (disc)
 * Callee   : `sub_252BE8`, at 0x00252BE8 (disc)
 * Callee   : `sub_252CA8`, at 0x00252CA8 (disc)
 * Callee   : `sub_277AF8`, at 0x00277AF8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00899660, 0x0089E830, 0x0089EB9C (disc),
 *            the slots of the three TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 456 bytes at
 *            0x002B4750 are reproduced, the linked TOC entries hold what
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_2B4750.cpp
 *     disc: match: 456 bytes at 0x2B4750, and its TOC entries at 0x899660,
 *       0x89E830, 0x89EB9C, and its strings at 0x1001C1A8, 0x10022FA8
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it calls `sub_251408` and returns
 * `0`; otherwise it calls `sub_251C78` and `sub_277AF8` and `sub_252828`
 * and `sub_2520F8` and returns `1`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and seven calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_251408` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_251C78` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_2520F8` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).  `sub_252828` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_252BE8` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).  `sub_252CA8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, the first time with
 * `lwz r4,-0x1384(r2)`; they do not follow each other.  The compiler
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
 * entry that holds a constant is the constant itself, so the literal of
 * the source is checked bit for bit; an entry that holds the address of a
 * string is relocated to the literal of the source; the gate gives each
 * literal (what a label of `.rodata` opens) a section of its own too, the
 * link places it at the address the disc's entry at the slot holds, and
 * the gate compares its bytes with the disc's there.
 *
 * The frame
 * ---------
 * The locals `l0`, `l1` and `l2` are in the frame of 192 bytes, above the
 * 112 bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The language.  The file is C++, as the game's own files are where
 *   this function lies (docs/COMPILER.md, the language of the game's
 *   files), and the code agrees: the condition of a C++ `if` is a `bool`,
 *   and the compiler lays the tests out as the disc has them; the same
 *   `if` in C gives other bytes.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The arguments of `sub_251408`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The arguments of `sub_252828`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The returned structure.  `sub_277AF8` returns `struct sub_2B4750_l2`:
 *   a structure comes back in memory, at an address the caller hands over
 *   as a hidden first argument, and the compiler gives it a slot after
 *   the locals, which the size of the disc's frame shows.  Only the
 *   fields the code reads are written; the structure's name and what else
 *   it holds are not known (docs/COMPILER.md, a structure returned in
 *   memory).
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The checks that fail into one block.  One `if` joins the failures of
 *   the tests with `||`, and the code they fail into comes once, at the
 *   end, after a `goto`: the compiler then lays out the failure after the
 *   first test and each later test away from it, as the disc does.
 *   Generated bindings check their arguments so,
 *   `if (!a || !b) goto error;`; two `if`s, or the same `if` in C, put
 *   the failure out of the way (docs/COMPILER.md, checks that fail into
 *   one block).
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_2B4750` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_2B4750_l2 {
    unsigned int f_0;
};

extern "C" {
extern void sub_251408(int, const char *, void *);
extern float sub_251C78(int, int, float);
extern void sub_2520F8(int, void *, const char *);
extern char *sub_252828(int, unsigned int *, int);
extern int sub_252BE8(int, int, void *);
extern int sub_252CA8(int, int, int, void *);
extern struct sub_2B4750_l2 sub_277AF8(unsigned int, float, float, float);
}

extern "C" int sub_2B4750(int p0)
{
    unsigned int l0;
    char l1[12];
    struct sub_2B4750_l2 l2;
    if (sub_252CA8(p0, 1, 0, l1) == 0 || sub_252CA8(p0, 2, 0, l1) == 0
            || sub_252CA8(p0,
                          3,
                          0,
                          l1) == 0 || sub_252CA8(p0,
                          4,
                          0,
                          l1) == 0 || sub_252BE8(p0,
                          5,
                          l1) == 0)
        goto e0;
    {
        float r6 = sub_251C78(p0, 1, 0.0f);
        float r7 = sub_251C78(p0, 2, 0.0f);
        float r8 = sub_251C78(p0, 3, 0.0f);
        float r9 = sub_251C78(p0, 4, 0.0f);
        l2 = sub_277AF8((int)r6, r7, r8, r9);
        l0 = l2.f_0;
        char *r11 = sub_252828(p0, &l0, 4);
        sub_2520F8(p0, r11, "moby_handle");
        return 1;
    }
e0:
    sub_251408(p0, "#ferror in function 'space_combat_spawn_enemy'.", l1);
    return 0;
}
