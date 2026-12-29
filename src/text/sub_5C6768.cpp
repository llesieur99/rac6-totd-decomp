/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_59E170`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5C6768`
 * Address  : 0x005C6768
 * Extent   : 0x005C6768 .. 0x005C6820 (184 bytes, 46 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_59E170`, at 0x0059E170 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A84BC (disc), the TOC entry it reads
 * Global   : `g_10690D60`, at 0x10690D60 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 184 bytes at
 *            0x005C6768 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A84BC.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entry at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5C6768.cpp
 *     disc: match: 184 bytes at 0x5C6768, and its TOC entries at 0x8A84BC
 *
 * What the code does
 * ------------------
 * It writes a value computed from the 32-bit field at 0x8 of its first
 * argument and the pointer at 0xAC of the global `g_10690D60`, advanced
 * by 0x7F into the 32-bit field at 0xAC of the global `g_10690D60`. It
 * calls `sub_59E170` and passes it a value computed from the pointer at
 * 0xAC of the global `g_10690D60`, advanced by 0x7F and the 32-bit field
 * at 0xA4 of the global `g_10690D60`. It writes eight fields, at offsets
 * from 0x14 to 0x30 of the object its first argument points to.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.  `sub_59E170` is not a function of
 * the game but a TOC-adjusting stub the linker put between the functions:
 * the call goes through it, and the link step writes the TOC restore
 * after the call, as the disc has it (docs/ABI.md, the stub groups and
 * the import stubs).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r8,-0x79A0(r2)`.  The base is the module descriptor's for this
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
 * * The arguments of `sub_59E170`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r5`, `r6`, `r7`, `r8`, `r9`, `r10` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5C6768_s0`, `struct sub_5C6768_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_5C6768` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5C6768_s0;
struct sub_5C6768_s1;
struct sub_5C6768_s0 {
    char pad_0[0xA4];
    unsigned int f_a4;
    char pad_a8[0x4];
    char *f_ac;
};
struct sub_5C6768_s1 {
    char pad_0[0x8];
    unsigned int f_8;
    char pad_c[0x8];
    unsigned int f_14;
    unsigned int f_18;
    unsigned int f_1c;
    unsigned int f_20;
    unsigned int f_24;
    unsigned int f_28;
    unsigned int f_2c;
    unsigned int f_30;
};

extern "C" {
extern struct sub_5C6768_s0 g_10690D60[];
extern unsigned int sub_59E170(void *);
}

extern "C" void sub_5C6768(struct sub_5C6768_s1 *p0)
{
    unsigned int v0 = p0->f_8;
    char *v1 = g_10690D60->f_ac;
    g_10690D60->f_ac =
        (char *)((v0 * (v0 << 2)) + ((unsigned int)(v1 + 0x7F) & 0xFFFFFF80));
    unsigned int r0 =
        sub_59E170((void *)(((unsigned int)(v1 + 0x7F) & 0xFFFFFF80)
                + g_10690D60->f_a4));
    p0->f_30 = 0x100000;
    p0->f_2c = (v0 | (v0 << 0x10));
    p0->f_28 = -0xDFBC400;
    p0->f_24 = 0xAAE4;
    p0->f_20 = -0x80000000;
    p0->f_1c = 0x30101;
    p0->f_18 = 0x19529;
    p0->f_14 = r0;
}
