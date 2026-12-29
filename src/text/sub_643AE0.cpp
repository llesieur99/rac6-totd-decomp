/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_643AE0`
 * Address  : 0x00643AE0
 * Extent   : 0x00643AE0 .. 0x00643BB0 (208 bytes, 52 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5AA3C0`, at 0x005AA3C0 (disc)
 * Callee   : `sub_83984C`, at 0x0083984C (disc)
 * Callee   : `sub_83988C`, at 0x0083988C (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A9A18, 0x008A9A1C, 0x008A9A20, 0x008A9A24 (disc),
 *            the slots of the four TOC entries it reads
 * Global   : `g_100E6C00`, at 0x100E6C00 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10722D88`, at 0x10722D88 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 208 bytes at
 *            0x00643AE0 are reproduced, the linked TOC entries hold what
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_643AE0.cpp
 *     disc: match: 208 bytes at 0x643AE0, and its TOC entries at 0x8A9A18,
 *       0x8A9A1C, 0x8A9A20, 0x8A9A24, and its strings at 0x1002AA68
 *
 * What the code does
 * ------------------
 * It tests `v0 == -1`: when it holds, it calls `sub_83984C` and writes
 * one field. It calls `sub_5AA3C0` and `sub_83988C` and writes three
 * fields.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_83984C` is not a function of the game but the import
 * stub of a system library's function: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_83988C` is
 * not a function of the game but the import stub of a system library's
 * function: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lwz r31,-0x6440(r2)`; they follow each other, but the code first reads
 * them in another order than the disc lays them.  The compiler writes a
 * file's entries in the order of their first use, so another function of
 * the game's file reads one of them first, or the compiler's order of
 * their first use is not the code's.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * each slot is the base plus a displacement of the code, the `Slots`
 * line.  The gate compiles the file to the compiler's assembly, gives
 * each entry (`.tc32`) a section of its own, and links each at the slot
 * of the `Slots` line that holds its value on the disc, one slot each;
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds the address of a string is relocated to the literal
 * of the source; the gate gives each literal (what a label of `.rodata`
 * opens) a section of its own too, the link places it at the address the
 * disc's entry at the slot holds, and the gate compares its bytes with
 * the disc's there.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 416 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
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
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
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
 * * The globals.  Their types are not known: each is reached as bytes,
 *   and no structure is invented for any.  `g_` and the address on the
 *   disc make their aliases.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_643AE0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern char g_100E6C00[];
extern char g_106755B0[];
extern char g_10722D88[];
extern void sub_5AA3C0(int, void *, const char *, ...);
extern void sub_83984C(int);
extern void sub_83988C(void *, int, void *, int, int);
}

extern "C" void sub_643AE0(unsigned int p0, unsigned int p1)
{
    char l0[256];
    unsigned int v0 = *(const unsigned int *)g_100E6C00;
    if (v0 == -1) {
        sub_83984C(-1);
        *(unsigned int *)g_100E6C00 = v0;
    }
    *(unsigned int *)g_10722D88 = 0;
    *(unsigned int *)g_106755B0 = 0;
    sub_5AA3C0(2, l0, "/app_home/temp/input_level%d_%s.dat", p0, p1);
    sub_83988C(l0, 0x241, g_100E6C00, 0, 0);
    *(unsigned int *)g_10722D88 = 1;
}
