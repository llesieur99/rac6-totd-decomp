/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls `sub_6E35C0` and `sub_6E3624`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006DA1B0
 * Extent   : 0x006DA1B0 .. 0x006DA218 (104 bytes, 26 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6E35C0`, at 0x006E35C0 (disc)
 * Callee   : `sub_6E3624`, at 0x006E3624 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AAE80 (disc), the first of the two TOC entries it reads
 * Global   : `g_100E7118`, at 0x100E7118 (disc)
 * Global   : `g_107349EC`, at 0x107349EC (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 104 bytes at
 *            0x006DA1B0 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008AAE80.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6DA1B0.c
 *     disc: match: 104 bytes at 0x6DA1B0, and its TOC entries at 0x8AAE80
 *
 * What the code does
 * ------------------
 * It calls `sub_6E35C0` and writes one field. It tests `(int)r0 >= 0`:
 * when it holds, it calls `sub_6E3624`, writes one field and returns `1`;
 * otherwise it returns `0`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r9,-0x4FDC(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_6E35C0`.  The code hands it two, more than the
 *   one its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r4` before the call, and
 *   the compiler keeps no value nothing uses.
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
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
 * * The globals.  Their types are not known: each is reached as bytes,
 *   and no structure is invented for any.  `g_` and the address on the
 *   disc make their aliases.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_6DA1B0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char g_100E7118[];
extern char g_107349EC[];
extern unsigned int sub_6E35C0(int, int);
extern void sub_6E3624(unsigned int, unsigned int, int);

int sub_6DA1B0(int p0, unsigned int p1)
{
    unsigned int r0 = sub_6E35C0(p0, 0);
    *(unsigned int *)g_100E7118 = r0;
    if ((int)r0 >= 0) {
        *(unsigned int *)g_107349EC = p1;
        sub_6E3624(r0, p1, 0);
        return 1;
    } else {
        return 0;
    }
}
