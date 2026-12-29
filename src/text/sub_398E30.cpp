/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls seven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_398E30`
 * Address  : 0x00398E30
 * Extent   : 0x00398E30 .. 0x00398ED0 (160 bytes, 40 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24EE38`, at 0x0024EE38 (disc)
 * Callee   : `sub_24FCD8`, at 0x0024FCD8 (disc)
 * Callee   : `sub_251D98`, at 0x00251D98 (disc)
 * Callee   : `sub_252DB8`, at 0x00252DB8 (disc)
 * Callee   : `sub_489C18`, at 0x00489C18 (disc)
 * Callee   : `sub_48D0B0`, at 0x0048D0B0 (disc)
 * Callee   : `sub_521840`, at 0x00521840 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 160 bytes at
 *            0x00398E30 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_398E30.cpp
 *     disc: match: 160 bytes at 0x398E30
 *
 * What the code does
 * ------------------
 * It tests `p1 == 0`: when it holds, it calls `sub_252DB8` and
 * `sub_48D0B0` and `sub_489C18` and `sub_521840` and `sub_251D98` and
 * `sub_24EE38`; otherwise it calls `sub_252DB8` and `sub_48D0B0` and
 * `sub_489C18` and `sub_521840` and `sub_24FCD8` and `sub_251D98`.
 *
 * The extent
 * ----------
 * A frame and seven calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24EE38` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_24FCD8` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_251D98` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).  `sub_252DB8` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  Its last 4 bytes are a `nop` the
 * assembler writes, and the disc has it before the next function: the
 * compiler aligns on eight bytes a label only a branch reaches
 * (`.p2align 3`), the function's section takes that alignment, and its
 * size is rounded to it.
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
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_398E30` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern void sub_24EE38(void);
extern void sub_24FCD8(void);
extern void sub_251D98(void);
extern void sub_252DB8(void);
extern void sub_489C18(void);
extern void sub_48D0B0(int);
extern void sub_521840(void);
}

extern "C" void sub_398E30(int p0, int p1)
{
    if (p1 == 0) {
        sub_252DB8();
        sub_48D0B0(0);
        sub_489C18();
        sub_521840();
        sub_251D98();
        sub_24EE38();
    } else {
        sub_252DB8();
        sub_48D0B0(0x10);
        sub_489C18();
        sub_521840();
        sub_24FCD8();
        sub_251D98();
    }
}
