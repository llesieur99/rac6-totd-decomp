/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with one test: it writes 15 fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_53A670`
 * Address  : 0x0053A670
 * Extent   : 0x0053A670 .. 0x0053A6F0 (128 bytes, 32 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 128 bytes at
 *            0x0053A670 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_53A670.cpp
 *     disc: match: 128 bytes at 0x53A670
 *
 * What the code does
 * ------------------
 * It writes three fields. It tests a condition: when it holds, it writes
 * six fields; otherwise it writes six fields.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_53A670` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" void sub_53A670(char *p0, char *p1, char *p2)
{
    *(unsigned int *)(p0 + 0x390) = *(const unsigned int *)(p2 + 0x10);
    *(unsigned short *)(p0 + 0x398) = *(const unsigned short *)(p2 + 0x18);
    *(unsigned int *)(p0 + 0x394) = *(const unsigned int *)(p2 + 0x14);
    if ((*(const unsigned short *)(p1 + 0x4) & 8) != 0) {
        *(unsigned short *)(p0 + 0x39A) = 0;
        *(unsigned short *)(p0 + 0x39C) = 0;
        *(unsigned short *)(p0 + 0x3A0) = 0;
        *(unsigned short *)(p0 + 0x3A2) = 0;
        *(unsigned short *)(p0 + 0x3A4) = 0;
        *(unsigned short *)(p0 + 0x3A6) = 0;
    } else {
        *(unsigned short *)(p0 + 0x39A) = *(const unsigned short *)(p2 + 0x1A);
        *(unsigned short *)(p0 + 0x39C) = *(const unsigned short *)(p2 + 0x1C);
        *(unsigned short *)(p0 + 0x3A0) = *(const unsigned short *)(p2 + 0x1E);
        *(unsigned short *)(p0 + 0x3A2) = *(const unsigned short *)(p2 + 0x20);
        *(unsigned short *)(p0 + 0x3A4) = *(const unsigned short *)(p2 + 0x22);
        *(unsigned short *)(p0 + 0x3A6) = *(const unsigned short *)(p2 + 0x24);
    }
}
