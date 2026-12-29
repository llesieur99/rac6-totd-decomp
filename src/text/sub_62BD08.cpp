/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_62BD08`
 * Address  : 0x0062BD08
 * Extent   : 0x0062BD08 .. 0x0062BDC8 (192 bytes, 48 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_59E0D0`, at 0x0059E0D0 (disc)
 * Callee   : `sub_59E300`, at 0x0059E300 (disc)
 * Callee   : `sub_59E3D0`, at 0x0059E3D0 (disc)
 * Callee   : `sub_5BE0C0`, at 0x005BE0C0 (disc)
 * Callee   : `sub_5BE1F0`, at 0x005BE1F0 (disc)
 * Callee   : `sub_6AA358`, at 0x006AA358 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A947C, 0x008A9480, 0x008A9484 (disc),
 *            the slots of the three TOC entries it reads
 * Global   : `g_10673280`, at 0x10673280 (disc)
 * Global   : `g_10675600`, at 0x10675600 (disc)
 * Global   : `g_10721C00`, at 0x10721C00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 192 bytes at
 *            0x0062BD08 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_62BD08.cpp
 *     disc: match: 192 bytes at 0x62BD08, and its TOC entries at 0x8A947C,
 *       0x8A9480, 0x8A9484
 *
 * What the code does
 * ------------------
 * It calls `sub_6AA358`. It tests `g_10721C00->f_440 != 0`: when it
 * holds, it writes two fields; otherwise it writes one field. It calls
 * `sub_5BE0C0` and `sub_59E0D0` and `sub_59E3D0` and `sub_59E300` and
 * `sub_5BE1F0` and writes four fields.
 *
 * The extent
 * ----------
 * A frame and six calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_59E0D0` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_59E300` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_59E3D0` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, the first time with
 * `lwz r31,-0x69DC(r2)`; they follow each other, but the code first reads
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
 * is relocated to the global, which the link places at its disc address.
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
 * * The arguments of `sub_5BE0C0`.  The code hands it none, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r3`, `r9` is its own.
 * * The arguments of `sub_5BE1F0`.  The code hands it none, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r7` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_62BD08_s0`, `struct sub_62BD08_s1` stand for what a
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_62BD08` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_62BD08_s0;
struct sub_62BD08_s1;
struct sub_62BD08_s0 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_62BD08_s1 {
    char pad_0[0x438];
    unsigned int f_438;
    unsigned int f_43c;
    unsigned char f_440;
    char pad_441[0xF];
    unsigned int f_450;
    char pad_454[0x4];
    unsigned int f_458;
    char pad_45c[0x4];
    unsigned char f_460;
    char pad_461[0x423];
    unsigned int f_884;
};

extern "C" {
extern char g_10673280[];
extern struct sub_62BD08_s0 g_10675600[];
extern struct sub_62BD08_s1 g_10721C00[];
extern void sub_59E0D0(void);
extern void sub_59E300(unsigned long long);
extern void sub_59E3D0(int);
extern void sub_5BE0C0(void);
extern void sub_5BE1F0(void);
extern void sub_6AA358(unsigned long long);
}

extern "C" void sub_62BD08(void)
{
    sub_6AA358(((unsigned long long)(unsigned int)g_10721C00 + 0x474));
    sub_6AA358(((unsigned long long)(unsigned int)g_10721C00));
    if (g_10721C00->f_440 != 0) {
        g_10721C00->f_43c = 0;
        g_10721C00->f_440 = 1;
    } else {
        g_10721C00->f_438 = g_10721C00->f_440;
    }
    g_10721C00->f_450 = 0;
    g_10721C00->f_458 = 0;
    sub_5BE0C0();
    sub_59E0D0();
    sub_59E3D0(0x20000);
    sub_59E300(((unsigned long long)(unsigned int)g_10673280));
    g_10675600->f_4 = (g_10721C00->f_884 + g_10675600->f_4);
    sub_5BE1F0();
    g_10721C00->f_460 = 0;
}
