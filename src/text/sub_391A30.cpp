/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of twelve calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_391A30`
 * Address  : 0x00391A30
 * Extent   : 0x00391A30 .. 0x00391AB0 (128 bytes, 32 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            places it at 0x3BEF14 by its unique bytes; the package is
 *            not run for this source, and a match there is not claimed
 * Callee   : `sub_24ECC8`, at 0x0024ECC8 (disc)
 * Callee   : `sub_24EDC8`, at 0x0024EDC8 (disc)
 * Callee   : `sub_250538`, at 0x00250538 (disc)
 * Callee   : `sub_250F18`, at 0x00250F18 (disc)
 * Callee   : `sub_251768`, at 0x00251768 (disc)
 * Callee   : `sub_251A28`, at 0x00251A28 (disc)
 * Callee   : `sub_251E48`, at 0x00251E48 (disc)
 * Callee   : `sub_252D78`, at 0x00252D78 (disc)
 * Callee   : `sub_274DC8`, at 0x00274DC8 (disc)
 * Callee   : `sub_398CC0`, at 0x00398CC0 (disc)
 * Callee   : `sub_51BD20`, at 0x0051BD20 (disc)
 * Callee   : `sub_839EEC`, at 0x00839EEC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 128 bytes at
 *            0x00391A30 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_391A30.cpp
 *     disc: match: 128 bytes at 0x391A30
 *
 * What the code does
 * ------------------
 * It calls `sub_250538` and passes it nothing. It then calls `sub_398CC0`
 * and passes it nothing. It then calls `sub_24ECC8` and passes it
 * nothing. It then calls `sub_251A28` and passes it nothing. It then
 * calls `sub_252D78` and passes it nothing. It then calls `sub_251E48`
 * and passes it nothing. It then calls `sub_251768` and passes it
 * nothing. It then calls `sub_274DC8` and passes it nothing. It then
 * calls `sub_250F18` and passes it nothing. It then calls `sub_24EDC8`
 * and passes it nothing. It then calls `sub_51BD20` and passes it
 * nothing. It then calls `sub_839EEC` and passes it 14.
 *
 * The extent
 * ----------
 * A frame and twelve calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  `sub_24ECC8` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_24EDC8` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).  `sub_250538` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_250F18` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_251768` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).  `sub_251A28` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_251E48` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).  `sub_252D78` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_839EEC` is not a function of the game but the import stub of a
 * system library's function: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_391A30` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern void sub_24ECC8(void);
extern void sub_24EDC8(void);
extern void sub_250538(void);
extern void sub_250F18(void);
extern void sub_251768(void);
extern void sub_251A28(void);
extern void sub_251E48(void);
extern void sub_252D78(void);
extern void sub_274DC8(void);
extern void sub_398CC0(void);
extern void sub_51BD20(void);
extern void sub_839EEC(int);
}

extern "C" void sub_391A30(void)
{
    sub_250538();
    sub_398CC0();
    sub_24ECC8();
    sub_251A28();
    sub_252D78();
    sub_251E48();
    sub_251768();
    sub_274DC8();
    sub_250F18();
    sub_24EDC8();
    sub_51BD20();
    sub_839EEC(0xE);
}
