/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_384E00`
 * Address  : 0x00384E00
 * Extent   : 0x00384E00 .. 0x00384EB0 (176 bytes, 44 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_384758`, at 0x00384758 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A21EC (disc), the TOC entry it reads
 * Global   : `g_101CB218`, at 0x101CB218 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 176 bytes at
 *            0x00384E00 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A21EC.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_384E00.cpp
 *     disc: match: 176 bytes at 0x384E00, and its TOC entries at 0x8A21EC
 *
 * What the code does
 * ------------------
 * It calls `sub_384758` and passes it its first argument. It then calls
 * the function whose pointer is the 32-bit field at 0x54 of the object
 * pointed to by the pointer at 0x0 of its first argument, and passes it
 * two arguments: its first argument and the address of the global
 * `g_101CB218`. It then calls `sub_252E28` and passes it two arguments:
 * the address of a local of its frame and 12. It writes the 32-bit field
 * at 0x14 of its first argument into a local of its frame; it writes 1
 * into a local of its frame; it writes 1 into a local of its frame. It
 * then calls `sub_24F0E8` and passes it two arguments: the address of a
 * local of its frame and the address of a local of its frame. It copies a
 * local of its frame to the 32-bit field at 0x324 of the object its first
 * argument points to.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  A call through a pointer owes
 * nothing to the link step: the pointer is the address of the function's
 * descriptor, `bctrl` jumps to the address in its first word with its
 * second in `r2`, the callee's TOC, and the caller's TOC waits in its
 * save slot at `0x28(r1)`, where the compiler stores it before the call
 * and loads it back after (docs/ABI.md).  `sub_24F0E8` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_252E28` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r4,0x22CC(r2)`.  The base is the module descriptor's for this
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
 * The locals `l0` and `l1` are in the frame of 288 bytes, above the 112
 * bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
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
 * * The arguments of `sub_24F0E8`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r9` is its own.
 * * The arguments of `sub_252E28`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_384E00_l0`, `struct sub_384E00_l1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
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
 * * The name.  `sub_384E00` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_384E00_l0 {
    unsigned int f_0;
    char pad_4[12];
};
struct sub_384E00_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
    char pad_7f[1];
};

extern "C" {
extern char g_101CB218[];
extern void sub_24F0E8(struct sub_384E00_l0 *, void *);
extern void sub_252E28(void *, int);
extern void sub_384758(void *);
}

extern "C" void sub_384E00(char *p0)
{
    struct sub_384E00_l0 l0;
    struct sub_384E00_l1 l1;
    sub_384758(p0);
    char *v0 = *(char *const *)p0;
    char *v1 = *(char *const *)(v0 + 0x54);
    ((void (*)(void *, void *))v1)(p0, g_101CB218);
    sub_252E28(&l1, 0xC);
    l1.f_7e = 1;
    l1.f_0 = *(const unsigned int *)(p0 + 0x14);
    l1.f_64 = 1;
    sub_24F0E8(&l0, &l1);
    *(unsigned int *)(p0 + 0x324) = l0.f_0;
}
