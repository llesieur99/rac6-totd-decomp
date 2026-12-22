/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006DCAB8
 * Extent   : 0x006DCAB8 .. 0x006DCB64 (172 bytes, 43 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6DE8B4`, at 0x006DE8B4 (disc)
 * Callee   : `sub_70BAD4`, at 0x006E0464 (disc)
 * Callee   : `sub_70BAF8`, at 0x006E0488 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 172 bytes at
 *            0x006DCAB8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, linked at the measured address with the callees at their
 * retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6DCAB8.c
 *     disc: match: 172 bytes at 0x6DCAB8
 *
 * What the code does
 * ------------------
 * It calls `sub_70BAD4`. It tests `((p0 >> 0x18) & 0x1F) != 5`: when it
 * holds, it sets the result to `0`; otherwise it calls `sub_6DE8B4` and
 * tests again. It calls `sub_70BAF8`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_70BAD4`.  The code hands it one, more than the
 *   none its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r3` before the call, and
 *   the compiler keeps no value nothing uses.
 * * The arguments of `sub_70BAF8`.  The code hands it none, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r3`, `r9` is its own.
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
 * * The result.  A variable holds the value each side gives, and one
 *   `return` hands it on: on the disc, the sides' values meet before the
 *   return.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_6DCAB8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char *sub_6DE8B4(int);
extern void sub_70BAD4(int);
extern void sub_70BAF8(void);

int sub_6DCAB8(int p0)
{
    sub_70BAD4(0x502);
    unsigned long long rv0;
    if (((p0 >> 0x18) & 0x1F) != 5) {
        rv0 = 0;
    } else {
        char *r2 = sub_6DE8B4(p0);
        if (r2 != 0) {
            rv0 =
                (((signed char)*(const unsigned char *)(r2 + 0xD8) << 7)
                        + (signed char)*(const unsigned char *)(r2 + 0xD9));
        } else {
            rv0 = 0;
        }
    }
    sub_70BAF8();
    return rv0;
}
