/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of eight calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1F9D28`
 * Address  : 0x001F9D28
 * Extent   : 0x001F9D28 .. 0x001F9E50 (296 bytes, 74 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_218778`, at 0x00218778 (disc)
 * Callee   : `sub_218790`, at 0x00218790 (disc)
 * Callee   : `sub_2187B0`, at 0x002187B0 (disc)
 * Callee   : `sub_2187D0`, at 0x002187D0 (disc)
 * Callee   : `sub_2187E8`, at 0x002187E8 (disc)
 * Callee   : `sub_218800`, at 0x00218800 (disc)
 * Callee   : `sub_218CF0`, at 0x00218CF0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00895AEC (disc), the first of the 15 TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 296 bytes at
 *            0x001F9D28 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x00895AEC.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1F9D28.cpp
 *     disc: match: 296 bytes at 0x1F9D28, and its TOC entries at 0x895AEC
 *
 * What the code does
 * ------------------
 * It calls `sub_218778` and passes it six arguments: its first argument;
 * 91; the float constant 20.0; the float constant 7.0; the float constant
 * 2.5; and the float constant 13.0. It then calls `sub_218790` and passes
 * it five arguments: its first argument; the float constant 10.0; the
 * float constant 1.25; the float constant 40.0; and the float constant
 * 80.0. It then calls `sub_2187B0` and passes it six arguments: its first
 * argument; 0x43C; 2; the float constant 0.2; the float constant 9.0; and
 * the float constant 13.0. It then calls `sub_2187D0` and passes it four
 * arguments: its first argument; the float constant 0.5; the float
 * constant 13.0; and the float constant 99.0. It then calls `sub_2187E8`
 * and passes it three arguments: its first argument; the float constant
 * 12.0; and the float constant 99.0. It then calls `sub_218800` and
 * passes it three arguments: its first argument; 14; and 0. It then calls
 * the function whose pointer is the 32-bit field at 0x24 of the object
 * pointed to by the pointer at 0x0 of its first argument, and passes it
 * five arguments: its first argument; the 32-bit field at 0x14 of its
 * first argument; the float constant 1.0; the float constant 1.0; and the
 * float constant 0.05. It then calls `sub_218CF0` and passes it its first
 * argument.
 *
 * The extent
 * ----------
 * A frame and eight calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  A call through a pointer owes
 * nothing to the link step: the pointer is the address of the function's
 * descriptor, `bctrl` jumps to the address in its first word with its
 * second in `r2`, the callee's TOC, and the caller's TOC waits in its
 * save slot at `0x28(r1)`, where the compiler stores it before the call
 * and loads it back after (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads 15 entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lfs f30,0x5BC0(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes 15 four-byte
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
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_1F9D28` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern void sub_218778(void *, int, float, float, float, float);
extern void sub_218790(void *, float, float, float, float);
extern void sub_2187B0(void *, int, int, float, float, float);
extern void sub_2187D0(void *, float, float, float);
extern void sub_2187E8(void *, float, float);
extern void sub_218800(void *, int, int);
extern void sub_218CF0(void *);
}

extern "C" void sub_1F9D28(char *p0)
{
    sub_218778(p0, 0x5B, 20.0f, 7.0f, 2.5f, 13.0f);
    sub_218790(p0, 10.0f, 1.25f, 40.0f, 80.0f);
    sub_2187B0(p0, 0x43C, 2, 0.2f, 9.0f, 13.0f);
    sub_2187D0(p0, 0.5f, 13.0f, 99.0f);
    sub_2187E8(p0, 12.0f, 99.0f);
    sub_218800(p0, 0xE, 0);
    char *v0 = *(char *const *)p0;
    char *v1 = *(char *const *)(v0 + 0x24);
    ((void (*)(void *, unsigned int, float, float, float))v1)(p0,
     *(const unsigned int *)(p0 + 0x14),
     1.0f,
     1.0f,
     0.05f);
    sub_218CF0(p0);
}
