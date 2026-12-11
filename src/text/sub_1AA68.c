/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls a function through a pointer.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0001AA68
 * Extent   : 0x0001AA68 .. 0x0001AABC (84 bytes, 21 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008881C4 (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 84 bytes at
 *            0x0001AA68 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008881C4.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1AA68.c
 *     disc: match: 84 bytes at 0x1AA68, and its TOC entries at 0x8881C4
 *
 * What the code does
 * ------------------
 * It calls the function whose pointer is the 32-bit field at 0x24 of the
 * object pointed to by the pointer at 0x0 of the object pointed to by the
 * pointer at 0x10 of its first argument, and passes it two arguments: the
 * 32-bit field at 0x10 of its first argument and 0x6C. It writes the
 * float constant 1.0 into the float field at 0x4 of the object the first
 * call returns.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  A call
 * through a pointer owes nothing to the link step: the pointer is the
 * address of the function's descriptor, `bctrl` jumps to the address in
 * its first word with its second in `r2`, the callee's TOC, and the
 * caller's TOC waits in its save slot at `0x28(r1)`, where the compiler
 * stores it before the call and loads it back after (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lfs f0,-0x7D74(r2)`.  The base is the module descriptor's for this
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
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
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
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_1AA68` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

void sub_1AA68(char *p0)
{
    char *v0 = *(char *const *)(p0 + 0x10);
    char *v1 = *(char *const *)v0;
    char *v2 = *(char *const *)(v1 + 0x24);
    char *r0 = ((char *(*)(char *, int))v2)(v0, 0x6C);
    *(float *)(r0 + 0x4) = 1.0f;
}
