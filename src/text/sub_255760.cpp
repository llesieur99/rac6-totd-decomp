/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of eleven calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_255760`
 * Address  : 0x00255760
 * Extent   : 0x00255760 .. 0x00255A18 (696 bytes, 174 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_252858`, at 0x00252858 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00898058, 0x0089805C, 0x00898060, 0x00898064,
 *            0x00898068, 0x0089806C, 0x00898070, 0x00898074,
 *            0x00898078, 0x0089807C, 0x00898080, 0x00898084,
 *            0x00898088, 0x0089808C, 0x00898090, 0x00898094,
 *            0x00898098, 0x0089809C, 0x008980A0, 0x008980A4,
 *            0x008980A8, 0x008980AC, 0x008980B0, 0x008980B4,
 *            0x008980B8, 0x008980BC, 0x008980C0, 0x008980C4,
 *            0x008980C8, 0x008980CC, 0x008980D0 (disc),
 *            the slots of the 31 TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 696 bytes at
 *            0x00255760 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entries at their slots and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_255760.cpp
 *     disc: match: 696 bytes at 0x255760, and its TOC entries at 0x898058,
 *       0x89805C, 0x898060, 0x898064, 0x898068, 0x89806C, 0x898070, 0x898074,
 *       0x898078, 0x89807C, 0x898080, 0x898084, 0x898088, 0x89808C, 0x898090,
 *       0x898094, 0x898098, 0x89809C, 0x8980A0, 0x8980A4, 0x8980A8, 0x8980AC,
 *       0x8980B0, 0x8980B4, 0x8980B8, 0x8980BC, 0x8980C0, 0x8980C4, 0x8980C8,
 *       0x8980CC, 0x8980D0
 *
 * What the code does
 * ------------------
 * It writes the float constant -156.0 into the float field at 0x0 of the
 * member 0x70 bytes into its first argument; it writes the float constant
 * -144.0 into the float field at 0x4 of the member 0x70 bytes into its
 * first argument; it writes the float constant -0.0 into the float field
 * at 0x8 of the member 0x70 bytes into its first argument; it writes the
 * float constant -0.0 into the float field at 0xC of the member 0x70
 * bytes into its first argument. It calls `sub_252858` and passes it two
 * arguments: the address 0x6C bytes into its first argument and 1. It
 * writes the float constant -123.0 into the float field at 0x0 of the
 * member 0x1C8 bytes into its first argument; it writes the float
 * constant -134.0 into the float field at 0x4 of the member 0x1C8 bytes
 * into its first argument; it writes the float constant -46.0 into the
 * float field at 0x8 of the member 0x1C8 bytes into its first argument;
 * it writes the float constant -49.0 into the float field at 0xC of the
 * member 0x1C8 bytes into its first argument. It then calls `sub_252858`
 * and passes it two arguments: the address 0x1C4 bytes into its first
 * argument and 1. It writes the float constant -47.0 into the float field
 * at 0x0 of the member 0x3CC bytes into its first argument; it writes the
 * float constant -123.0 into the float field at 0x4 of the member 0x3CC
 * bytes into its first argument; it writes the float constant -38.0 into
 * the float field at 0x8 of the member 0x3CC bytes into its first
 * argument; it writes the float constant -117.0 into the float field at
 * 0xC of the member 0x3CC bytes into its first argument. It then calls
 * `sub_252858` and passes it two arguments: the address 0x3C8 bytes into
 * its first argument and 1. It writes the float constant -32.0 into the
 * float field at 0x0 of the member 0x478 bytes into its first argument;
 * it writes the float constant -116.0 into the float field at 0x4 of the
 * member 0x478 bytes into its first argument; it writes the float
 * constant -24.0 into the float field at 0x8 of the member 0x478 bytes
 * into its first argument; it writes the float constant -96.0 into the
 * float field at 0xC of the member 0x478 bytes into its first argument.
 * It then calls `sub_252858` and passes it two arguments: the address
 * 0x474 bytes into its first argument and 1. It writes the float constant
 * -75.0 into the float field at 0x0 of the member 0x524 bytes into its
 * first argument; it writes the float constant -282.0 into the float
 * field at 0x4 of the member 0x524 bytes into its first argument; it
 * writes the float constant -59.0 into the float field at 0x8 of the
 * member 0x524 bytes into its first argument; it writes the float
 * constant -130.0 into the float field at 0xC of the member 0x524 bytes
 * into its first argument. It then calls `sub_252858` and passes it two
 * arguments: the address 0x520 bytes into its first argument and 1. It
 * writes the float constant -82.0 into the float field at 0x0 of the
 * member 0x274 bytes into its first argument; it writes the float
 * constant -282.0 into the float field at 0x4 of the member 0x274 bytes
 * into its first argument; it writes the float constant -37.0 into the
 * float field at 0x8 of the member 0x274 bytes into its first argument;
 * it writes the float constant -118.0 into the float field at 0xC of the
 * member 0x274 bytes into its first argument. It then calls `sub_252858`
 * and passes it two arguments: the address 0x270 bytes into its first
 * argument and 1. It writes the float constant -82.0 into the float field
 * at 0x0 of the member 0x7D4 bytes into its first argument; it writes the
 * float constant -282.0 into the float field at 0x4 of the member 0x7D4
 * bytes into its first argument; it writes the float constant -37.0 into
 * the float field at 0x8 of the member 0x7D4 bytes into its first
 * argument; it writes the float constant -130.0 into the float field at
 * 0xC of the member 0x7D4 bytes into its first argument. It then calls
 * `sub_252858` and passes it two arguments: the address 0x7D0 bytes into
 * its first argument and 1. It writes the float constant -85.0 into the
 * float field at 0x0 of the member 0x5D0 bytes into its first argument;
 * it writes the float constant -286.0 into the float field at 0x4 of the
 * member 0x5D0 bytes into its first argument; it writes the float
 * constant -34.0 into the float field at 0x8 of the member 0x5D0 bytes
 * into its first argument; it writes the float constant -275.0 into the
 * float field at 0xC of the member 0x5D0 bytes into its first argument.
 * It then calls `sub_252858` and passes it two arguments: the address
 * 0x5CC bytes into its first argument and 1. It writes the float constant
 * -87.0 into the float field at 0x0 of the member 0x67C bytes into its
 * first argument; it writes the float constant -296.0 into the float
 * field at 0x4 of the member 0x67C bytes into its first argument; it
 * writes the float constant -32.0 into the float field at 0x8 of the
 * member 0x67C bytes into its first argument; it writes the float
 * constant -279.0 into the float field at 0xC of the member 0x67C bytes
 * into its first argument. It then calls `sub_252858` and passes it two
 * arguments: the address 0x678 bytes into its first argument and 1. It
 * writes the float constant -91.0 into the float field at 0x0 of the
 * member 0x728 bytes into its first argument; it writes the float
 * constant -256.0 into the float field at 0x4 of the member 0x728 bytes
 * into its first argument; it writes the float constant -85.0 into the
 * float field at 0x8 of the member 0x728 bytes into its first argument;
 * it writes the float constant -138.0 into the float field at 0xC of the
 * member 0x728 bytes into its first argument. It then calls `sub_252858`
 * and passes it two arguments: the address 0x724 bytes into its first
 * argument and 1. It writes the float constant -85.0 into the float field
 * at 0x0 of the member 0x320 bytes into its first argument; it writes the
 * float constant -275.0 into the float field at 0x4 of the member 0x320
 * bytes into its first argument; it writes the float constant -34.0 into
 * the float field at 0x8 of the member 0x320 bytes into its first
 * argument; it writes the float constant -144.0 into the float field at
 * 0xC of the member 0x320 bytes into its first argument. It then calls
 * `sub_252858` and passes it two arguments: the address 0x31C bytes into
 * its first argument and 1.
 *
 * The extent
 * ----------
 * A frame and eleven calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.  `sub_252858` is not a function of
 * the game but a TOC-adjusting stub the linker put between the functions:
 * the call goes through it, and the link step writes the TOC restore
 * after the call, as the disc has it (docs/ABI.md, the stub groups and
 * the import stubs).
 *
 * The TOC
 * -------
 * The function reads 31 entries of the TOC, the first time with
 * `lfs f3,-0x7EC0(r2)`; they follow each other, but the code first reads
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
 * entries are compared too: an entry that holds a constant is the
 * constant itself, so the literal of the source is checked bit for bit.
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
 * * The arguments of `sub_252858`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r7`, `r8`, `r9`, `r10` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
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
 * * The name.  `sub_255760` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern void sub_252858(void *, int);
}

extern "C" void sub_255760(char *p0)
{
    char *q0 = p0 + 0x70;
    char *q1 = p0 + 0x6C;
    *(float *)q0 = -156.0f;
    *(float *)(q0 + 0x4) = -144.0f;
    *(float *)(q0 + 0x8) = -0.0f;
    *(float *)(q0 + 0xC) = -0.0f;
    sub_252858(q1, 1);
    char *q2 = p0 + 0x1C8;
    char *q3 = p0 + 0x1C4;
    *(float *)q2 = -123.0f;
    *(float *)(q2 + 0x4) = -134.0f;
    *(float *)(q2 + 0x8) = -46.0f;
    *(float *)(q2 + 0xC) = -49.0f;
    sub_252858(q3, 1);
    char *q4 = p0 + 0x3CC;
    char *q5 = p0 + 0x3C8;
    *(float *)q4 = -47.0f;
    *(float *)(q4 + 0x4) = -123.0f;
    *(float *)(q4 + 0x8) = -38.0f;
    *(float *)(q4 + 0xC) = -117.0f;
    sub_252858(q5, 1);
    char *q6 = p0 + 0x478;
    char *q7 = p0 + 0x474;
    *(float *)q6 = -32.0f;
    *(float *)(q6 + 0x4) = -116.0f;
    *(float *)(q6 + 0x8) = -24.0f;
    *(float *)(q6 + 0xC) = -96.0f;
    sub_252858(q7, 1);
    char *q8 = p0 + 0x524;
    char *q9 = p0 + 0x520;
    *(float *)q8 = -75.0f;
    *(float *)(q8 + 0x4) = -282.0f;
    *(float *)(q8 + 0x8) = -59.0f;
    *(float *)(q8 + 0xC) = -130.0f;
    sub_252858(q9, 1);
    char *q10 = p0 + 0x274;
    char *q11 = p0 + 0x270;
    *(float *)q10 = -82.0f;
    *(float *)(q10 + 0x4) = -282.0f;
    *(float *)(q10 + 0x8) = -37.0f;
    *(float *)(q10 + 0xC) = -118.0f;
    sub_252858(q11, 1);
    char *q12 = p0 + 0x7D4;
    char *q13 = p0 + 0x7D0;
    *(float *)q12 = -82.0f;
    *(float *)(q12 + 0x4) = -282.0f;
    *(float *)(q12 + 0x8) = -37.0f;
    *(float *)(q12 + 0xC) = -130.0f;
    sub_252858(q13, 1);
    char *q14 = p0 + 0x5D0;
    char *q15 = p0 + 0x5CC;
    *(float *)q14 = -85.0f;
    *(float *)(q14 + 0x4) = -286.0f;
    *(float *)(q14 + 0x8) = -34.0f;
    *(float *)(q14 + 0xC) = -275.0f;
    sub_252858(q15, 1);
    char *q16 = p0 + 0x67C;
    char *q17 = p0 + 0x678;
    *(float *)q16 = -87.0f;
    *(float *)(q16 + 0x4) = -296.0f;
    *(float *)(q16 + 0x8) = -32.0f;
    *(float *)(q16 + 0xC) = -279.0f;
    sub_252858(q17, 1);
    char *q18 = p0 + 0x728;
    char *q19 = p0 + 0x724;
    *(float *)q18 = -91.0f;
    *(float *)(q18 + 0x4) = -256.0f;
    *(float *)(q18 + 0x8) = -85.0f;
    *(float *)(q18 + 0xC) = -138.0f;
    sub_252858(q19, 1);
    char *q20 = p0 + 0x320;
    char *q21 = p0 + 0x31C;
    *(float *)q20 = -85.0f;
    *(float *)(q20 + 0x4) = -275.0f;
    *(float *)(q20 + 0x8) = -34.0f;
    *(float *)(q20 + 0xC) = -144.0f;
    sub_252858(q21, 1);
}
