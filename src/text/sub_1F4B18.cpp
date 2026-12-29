/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with four tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1F4B18`
 * Address  : 0x001F4B18
 * Extent   : 0x001F4B18 .. 0x001F4C00 (232 bytes, 58 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10550`, at 0x00010550 (disc)
 * Callee   : `sub_113F0`, at 0x000113F0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00895924 (disc), the TOC entry it reads
 * Global   : `g_100608E8`, at 0x100608E8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 232 bytes at
 *            0x001F4B18 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x00895924.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1F4B18.cpp
 *     disc: match: 232 bytes at 0x1F4B18, and its TOC entries at 0x895924
 *
 * What the code does
 * ------------------
 * It calls `sub_10550` and `sub_113F0`. It tests `r1 != 0x232`: when it
 * holds, it tests again; otherwise it calls `sub_10550` and tests again.
 * It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r9,0x59EC(r2)`.  The base is the module descriptor's for this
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
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_1F4B18` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern char g_100608E8[];
extern char *sub_10550(void *);
extern int sub_113F0(void *);
}

extern "C" int sub_1F4B18(char *p0)
{
    char *q0 = p0 + 0x14B0;
    char *r0 = sub_10550(q0);
    int r1 = sub_113F0(r0);
    if (r1 != 0x232) {
        if (*(const unsigned char *)(p0 + 0x209C) != 0
                && !(*(const float *)(p0
                + 0x2090) < *(const float *)g_100608E8)) {
            char *v0 = *(char *const *)p0;
            char *v1 = *(char *const *)(v0 + 0x7C);
            unsigned char r2 = ((unsigned char (*)(void *, int))v1)(p0, 0x21C);
            return (unsigned char)r2;
        } else {
            return 0;
        }
    } else {
        char *r3 = sub_10550(q0);
        if (*(const unsigned int *)(r3 + 0x14) <= 1) {
            return 0;
        } else {
            if (*(const unsigned char *)(p0 + 0x209C) != 0
                    && !(*(const float *)(p0
                    + 0x2090) < *(const float *)g_100608E8)) {
                char *v2 = *(char *const *)p0;
                char *v3 = *(char *const *)(v2 + 0x7C);
                unsigned char r2 =
                    ((unsigned char (*)(void *, int))v3)(p0, 0x21C);
                return (unsigned char)r2;
            } else {
                return 0;
            }
        }
    }
}
