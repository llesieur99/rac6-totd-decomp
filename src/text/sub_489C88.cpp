/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of seven calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_489C88`
 * Address  : 0x00489C88
 * Extent   : 0x00489C88 .. 0x00489D08 (128 bytes, 32 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24EFB8`, at 0x0024EFB8 (disc)
 * Callee   : `sub_250608`, at 0x00250608 (disc)
 * Callee   : `sub_49DAF0`, at 0x0049DAF0 (disc)
 * Callee   : `sub_4A8208`, at 0x004A8208 (disc)
 * Callee   : `sub_4A8C00`, at 0x004A8C00 (disc)
 * Callee   : `sub_4A9210`, at 0x004A9210 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A687C (disc), the TOC entry it reads
 * Global   : `g_10690580`, at 0x10690580 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 128 bytes at
 *            0x00489C88 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A687C.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_489C88.cpp
 *     disc: match: 128 bytes at 0x489C88, and its TOC entries at 0x8A687C
 *
 * What the code does
 * ------------------
 * It calls `sub_24EFB8` and passes it nothing. It then calls `sub_250608`
 * and passes it nothing. It then calls `sub_4A9210` and passes it two
 * arguments: the result of the second call and the 32-bit field at 0x0 of
 * the global `g_10690580`. It then calls `sub_250608` and passes it
 * nothing. It then calls `sub_4A8C00` and passes it three arguments: the
 * result of the fourth call; its second argument; and the 32-bit field at
 * 0x0 of the global `g_10690580`. It then calls `sub_4A8208` and passes
 * it nothing. It then calls `sub_49DAF0` and passes it nothing.
 *
 * The extent
 * ----------
 * A frame and seven calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  `sub_24EFB8` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_250608` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r29,0x695C(r2)`.  The base is the module descriptor's for this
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
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_489C88` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern char g_10690580[];
extern void sub_24EFB8(void);
extern char *sub_250608(void);
extern void sub_49DAF0(void);
extern void sub_4A8208(void);
extern void sub_4A8C00(void *, void *, unsigned int);
extern void sub_4A9210(void *, unsigned int);
}

extern "C" void sub_489C88(int p0, int p1)
{
    sub_24EFB8();
    char *r1 = sub_250608();
    sub_4A9210(r1, *(const unsigned int *)g_10690580);
    char *r3 = sub_250608();
    sub_4A8C00(r3, (void *)p1, *(const unsigned int *)g_10690580);
    sub_4A8208();
    sub_49DAF0();
}
