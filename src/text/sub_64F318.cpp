/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_64F318`
 * Address  : 0x0064F318
 * Extent   : 0x0064F318 .. 0x0064F3E0 (200 bytes, 50 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_59E650`, at 0x0059E650 (disc)
 * Callee   : `sub_81A9A8`, at 0x0081A9A8 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A9B18 (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 200 bytes at
 *            0x0064F318 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A9B18.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_64F318.cpp
 *     disc: match: 200 bytes at 0x64F318, and its TOC entries at 0x8A9B18
 *
 * What the code does
 * ------------------
 * It calls `sub_59E650` and passes it three arguments: its first
 * argument; 0; and 0x90. It writes its second argument into the byte at
 * 0x80 of the object its first argument points to. It then calls
 * `sub_81A9A8` and passes it three arguments: its first argument; its
 * third argument; and 64. It writes the float constant 1.0 into the float
 * field at 0x3C of the object its first argument points to. It then calls
 * `sub_81A9A8` and passes it three arguments: the address 0x40 bytes into
 * its first argument; its fourth argument; and 48. It then calls
 * `sub_81A9A8` and passes it three arguments: the address 0x70 bytes into
 * its first argument; its fifth argument; and 16. It returns the result
 * of the fourth call.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  `sub_59E650` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lfs f0,-0x6344(r2)`.  The base is the module descriptor's for this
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
 * * The result of `sub_59E650`, which the code ignores.  The routine
 *   returns a value: it calls nothing, works on a copy of its first
 *   argument and leaves the argument itself in `r3` (docs/COMPILER.md, an
 *   ignored result); the type of the value is not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_64F318_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The name.  `sub_64F318` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_64F318_s0;
struct sub_64F318_s0 {
    char pad_0[0x3C];
    float f_3c;
    char pad_40[0x40];
    unsigned char f_80;
};

extern "C" {
extern char *sub_59E650(void *, int, int);
extern unsigned long long sub_81A9A8(void *, void *, int);
}

extern "C" unsigned long long sub_64F318(struct sub_64F318_s0 *p0,
                                         unsigned char p1,
                                         int p2,
                                         int p3,
                                         int p4)
{
    sub_59E650(p0, 0, 0x90);
    p0->f_80 = p1;
    sub_81A9A8(p0, (void *)p2, 0x40);
    p0->f_3c = 1.0f;
    char *q0 = (char *)p0 + 0x40;
    sub_81A9A8(q0, (void *)p3, 0x30);
    char *q1 = (char *)p0 + 0x70;
    unsigned long long r3 = sub_81A9A8(q1, (void *)p4, 0x10);
    return r3;
}
