/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 16 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_60C568`
 * Address  : 0x0060C568
 * Extent   : 0x0060C568 .. 0x0060C708 (416 bytes, 104 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_59E650`, at 0x0059E650 (disc)
 * Callee   : `sub_839A2C`, at 0x00839A2C (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A90C8 (disc), the TOC entry it reads
 * Global   : `g_1071F458`, at 0x1071F458 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 416 bytes at
 *            0x0060C568 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A90C8.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_60C568.cpp
 *     disc: match: 416 bytes at 0x60C568, and its TOC entries at 0x8A90C8
 *
 * What the code does
 * ------------------
 * It writes 0 into the 32-bit field at 0x4 of the global `g_1071F458`. It
 * calls `sub_59E650` and passes it three arguments: the address of a
 * local of its frame; 0; and 8. It writes 0 into a local of its frame; it
 * writes 0 into a local of its frame. It then calls `sub_839A2C` and
 * passes it two arguments: 0 and the address of a local of its frame. It
 * then calls `sub_59E650` and passes it three arguments: the address of a
 * local of its frame; 0; and 8. It writes 0 into a local of its frame; it
 * writes 0 into a local of its frame. It then calls `sub_839A2C` and
 * passes it two arguments: 1 and the address of a local of its frame. It
 * then calls `sub_59E650` and passes it three arguments: the address of a
 * local of its frame; 0; and 8. It writes 0 into a local of its frame; it
 * writes 0 into a local of its frame. It then calls `sub_839A2C` and
 * passes it two arguments: 2 and the address of a local of its frame. It
 * then calls `sub_59E650` and passes it three arguments: the address of a
 * local of its frame; 0; and 8. It writes 0 into a local of its frame; it
 * writes 0 into a local of its frame. It then calls `sub_839A2C` and
 * passes it two arguments: 3 and the address of a local of its frame. It
 * then calls `sub_59E650` and passes it three arguments: the address of a
 * local of its frame; 0; and 8. It writes 0 into a local of its frame; it
 * writes 0 into a local of its frame. It then calls `sub_839A2C` and
 * passes it two arguments: 4 and the address of a local of its frame. It
 * then calls `sub_59E650` and passes it three arguments: the address of a
 * local of its frame; 0; and 8. It writes 0 into a local of its frame; it
 * writes 0 into a local of its frame. It then calls `sub_839A2C` and
 * passes it two arguments: 5 and the address of a local of its frame. It
 * then calls `sub_59E650` and passes it three arguments: the address of a
 * local of its frame; 0; and 8. It writes 0 into a local of its frame; it
 * writes 0 into a local of its frame. It then calls `sub_839A2C` and
 * passes it two arguments: 6 and the address of a local of its frame. It
 * then calls `sub_59E650` and passes it three arguments: the address of a
 * local of its frame; 0; and 8. It writes 0 into a local of its frame; it
 * writes 0 into a local of its frame. It then calls `sub_839A2C` and
 * passes it two arguments: 7 and the address of a local of its frame.
 *
 * The extent
 * ----------
 * A frame and 16 calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  `sub_59E650` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_839A2C` is not a function of the
 * game but the import stub of a system library's function: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r9,-0x6D94(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a global is
 * relocated to the global, which the link places at its disc address.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 160 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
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
 * * The arguments of `sub_59E650`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The result of `sub_59E650`, which the code ignores.  The routine
 *   returns a value: it calls nothing, works on a copy of its first
 *   argument and leaves the argument itself in `r3` (docs/COMPILER.md, an
 *   ignored result); the type of the value is not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_60C568_l0`, `struct sub_60C568_s0` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_60C568` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_60C568_l0 {
    unsigned char f_0;
    unsigned char f_1;
};

struct sub_60C568_s0;
struct sub_60C568_s0 {
    char pad_0[0x4];
    unsigned int f_4;
};

extern "C" {
extern struct sub_60C568_s0 g_1071F458[];
extern char *sub_59E650(void *, int, int);
extern void sub_839A2C(int, void *);
}

extern "C" void sub_60C568(void)
{
    struct sub_60C568_l0 l0;
    g_1071F458->f_4 = 0;
    sub_59E650(&l0, 0, 8);
    l0.f_0 = 0;
    l0.f_1 = 0;
    sub_839A2C(0, &l0);
    sub_59E650(&l0, 0, 8);
    l0.f_0 = 0;
    l0.f_1 = 0;
    sub_839A2C(1, &l0);
    sub_59E650(&l0, 0, 8);
    l0.f_0 = 0;
    l0.f_1 = 0;
    sub_839A2C(2, &l0);
    sub_59E650(&l0, 0, 8);
    l0.f_0 = 0;
    l0.f_1 = 0;
    sub_839A2C(3, &l0);
    sub_59E650(&l0, 0, 8);
    l0.f_0 = 0;
    l0.f_1 = 0;
    sub_839A2C(4, &l0);
    sub_59E650(&l0, 0, 8);
    l0.f_0 = 0;
    l0.f_1 = 0;
    sub_839A2C(5, &l0);
    sub_59E650(&l0, 0, 8);
    l0.f_0 = 0;
    l0.f_1 = 0;
    sub_839A2C(6, &l0);
    sub_59E650(&l0, 0, 8);
    l0.f_0 = 0;
    l0.f_1 = 0;
    sub_839A2C(7, &l0);
}
