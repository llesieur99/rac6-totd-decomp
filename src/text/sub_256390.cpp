/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_256390`
 * Address  : 0x00256390
 * Extent   : 0x00256390 .. 0x00256444 (180 bytes, 45 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F998`, at 0x0024F998 (disc)
 * Callee   : `sub_252858`, at 0x00252858 (disc)
 * Callee   : `sub_264148`, at 0x00264148 (disc)
 * Callee   : `sub_268848`, at 0x00268848 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008980FC (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 180 bytes at
 *            0x00256390 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008980FC.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_256390.cpp
 *     disc: match: 180 bytes at 0x256390, and its TOC entries at 0x8980FC
 *
 * What the code does
 * ------------------
 * It calls `sub_268848` and passes it four arguments: the address 0x21CC
 * bytes into its first argument; its second argument; 0; and 0. It writes
 * 0 into the 32-bit field at 0x0 of the member 0x21D0 bytes into its
 * first argument; it writes a value computed from the float field at
 * 0x35B4 of its first argument and the float field at 0x21B8 of its first
 * argument into the float field at 0x4 of the member 0x21D0 bytes into
 * its first argument; it writes 0 into the 32-bit field at 0x8 of the
 * member 0x21D0 bytes into its first argument; it writes a value computed
 * from the float field at 0x35B4 of its first argument and the float
 * field at 0x21B8 of its first argument into the float field at 0xC of
 * the member 0x21D0 bytes into its first argument. It then calls
 * `sub_252858` and passes it two arguments: the address 0x21CC bytes into
 * its first argument and 1. It then calls `sub_264148` and passes it its
 * first argument. It then calls `sub_24F998` and passes it its first
 * argument.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  `sub_24F998` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_252858` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lfs f12,-0x7E24(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds a constant is the constant
 * itself, so the literal of the source is checked bit for bit.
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
 * * The arguments of `sub_252858`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_256390` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern void sub_24F998(void *);
extern void sub_252858(void *, int);
extern void sub_264148(void *);
extern void sub_268848(void *, int, int, int);
}

extern "C" void sub_256390(char *p0, int p1)
{
    char *q0 = p0 + 0x21CC;
    sub_268848(q0, p1, 0, 0);
    float v0 = *(const float *)(p0 + 0x35B4);
    float v1 = *(const float *)(p0 + 0x21B8);
    char *q1 = p0 + 0x21D0;
    *(unsigned int *)q1 = 0;
    *(unsigned int *)(q1 + 0x8) = 0;
    *(float *)(q1 + 0x4) = ((-v0 - v1) - 10.0f);
    *(float *)(q1 + 0xC) = ((-v0 - v1) - 10.0f);
    sub_252858(q0, 1);
    sub_264148(p0);
    sub_24F998(p0);
}
