/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_32FC98`
 * Address  : 0x0032FC98
 * Extent   : 0x0032FC98 .. 0x0032FD44 (172 bytes, 43 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_250BF8`, at 0x00250BF8 (disc)
 * Callee   : `sub_251298`, at 0x00251298 (disc)
 * Callee   : `sub_309778`, at 0x00309778 (disc)
 * Callee   : `sub_3CB018`, at 0x003CB018 (disc)
 * Callee   : `sub_46B3C0`, at 0x0046B3C0 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A0DC4 (disc), the first of the two TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 172 bytes at
 *            0x0032FC98 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A0DC4.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_32FC98.cpp
 *     disc: match: 172 bytes at 0x32FC98, and its TOC entries at 0x8A0DC4
 *
 * What the code does
 * ------------------
 * It calls `sub_309778` and passes it nothing. It then calls `sub_250BF8`
 * and passes it five arguments: 0x78; 0x448; the address 0x30 bytes into
 * its second argument; its second argument; and the float constant 1.0.
 * It then calls `sub_46B3C0` and passes it the result of the first call.
 * It then calls `sub_251298` and passes it two arguments: the 32-bit
 * field at 0x40 of the object the second call returns and its second
 * argument. It then calls `sub_3CB018` and passes it four arguments: its
 * second argument; the result of the second call; the float constant
 * 0.05; and 0.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  `sub_250BF8` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_251298` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lfs f1,0xEA4(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds a constant is the
 * constant itself, so the literal of the source is checked bit for bit.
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
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_32FC98` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern char *sub_250BF8(int, int, void *, void *, float);
extern void sub_251298(void *, void *);
extern char *sub_309778(void);
extern void sub_3CB018(void *, void *, float, int);
extern void sub_46B3C0(void *);
}

extern "C" void sub_32FC98(int p0, char *p1)
{
    char *r0 = sub_309778();
    char *q0 = p1 + 0x30;
    char *r1 = sub_250BF8(0x78, 0x448, q0, p1, 1.0f);
    unsigned int v0 = *(const unsigned int *)(r1 + 0x40);
    sub_46B3C0(r0);
    sub_251298((void *)v0, p1);
    sub_3CB018(p1, r1, 0.05f, 0);
}
