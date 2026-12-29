/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5BAC20`
 * Address  : 0x005BAC20
 * Extent   : 0x005BAC20 .. 0x005BACC4 (164 bytes, 41 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5ABA40`, at 0x005ABA40 (disc)
 * Callee   : `sub_6D9450`, at 0x006D9450 (disc)
 * Callee   : `sub_6DA168`, at 0x006DA168 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A82A0 (disc), the first of the three TOC entries it reads
 * Global   : `g_1067BF6C`, at 0x1067BF6C (disc)
 * Function : `sub_5BA9D8`, at 0x005BA9D8 (disc), its descriptor at 0x00878F88
 * Function : `sub_5BB0C8`, at 0x005BB0C8 (disc), its descriptor at 0x00879050
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 164 bytes at
 *            0x005BAC20 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A82A0.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5BAC20.cpp
 *     disc: match: 164 bytes at 0x5BAC20, and its TOC entries at 0x8A82A0
 *
 * What the code does
 * ------------------
 * It calls `sub_5ABA40` and `sub_6D9450` and writes one field. It tests
 * `r1 == 0`: when it holds, it calls `sub_6DA168` and a function through
 * a pointer and returns `1`; otherwise it returns `0`. It returns an
 * `int`.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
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
 * The TOC ------- The function reads three entries of the TOC, which
 * follow each other in the order the code first reads them, the first
 * time with `lwz r9,-0x7BBC(r2)`.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  The compiler writes three
 * four-byte entries (`.tc32`) for the file, the link lays them from the
 * slot, and the SDK's linker computes the displacements from the base,
 * which it takes 0x8000 past the start of the output's `.got`.  The bytes
 * of the entries are compared too: an entry that holds the address of a
 * global is relocated to the global, which the link places at its disc
 * address; an entry that holds the address of a function holds its
 * descriptor's - the function's name - and the link places the name at
 * the descriptor the disc has for it, the `Function` line; the gate
 * checks that this descriptor's first word is the function's code and its
 * second a TOC base.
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
 * * The arguments of `sub_6D9450`.  The code hands it four, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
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
 * * The functions whose address the code takes.  Their types are not
 *   known: `void (void)` is written, and the address of a function is the
 *   same whatever its type.
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_5BAC20` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern void sub_5BA9D8(void);
extern void sub_5BB0C8(void);
extern char g_1067BF6C[];
extern unsigned int sub_5ABA40(int);
extern int sub_6D9450(int, int, int, int);
extern void sub_6DA168(void *, void *);
}

extern "C" int sub_5BAC20(char *p0)
{
    unsigned int r0 = sub_5ABA40(1);
    *(unsigned int *)g_1067BF6C = r0;
    int r1 = sub_6D9450(0x10002, 0xA, 0, 2);
    if (r1 == 0) {
        sub_6DA168((void *)sub_5BB0C8, (void *)sub_5BA9D8);
        char *v0 = *(char *const *)p0;
        char *v1 = *(char *const *)(v0 + 0x30);
        ((void (*)(void *, int))v1)(p0, 1);
        return 1;
    } else {
        return 0;
    }
}
