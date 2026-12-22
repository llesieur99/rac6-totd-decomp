/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls `sub_7D5458` and `sub_7D53AC`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007CF3D8
 * Extent   : 0x007CF3D8 .. 0x007CF494 (188 bytes, 47 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_7D53AC`, at 0x007D53AC (disc)
 * Callee   : `sub_7D5458`, at 0x007D5458 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 188 bytes at
 *            0x007CF3D8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, linked at the measured address with the callees at their
 * retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7CF3D8.c
 *     disc: match: 188 bytes at 0x7CF3D8
 *
 * What the code does
 * ------------------
 * It calls `sub_7D5458` and `sub_7D53AC`. It tests `v0 != 0`: when it
 * holds, it tests again; otherwise it returns `0`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * What is still a hypothesis
 * --------------------------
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_7CF3D8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_7D53AC(char *);
extern void sub_7D5458(char *);

int sub_7CF3D8(char *p0)
{
    char *q0 = p0 + 0xC;
    sub_7D5458(q0);
    unsigned char v0 = *(const unsigned char *)(p0 + 0xE5);
    sub_7D53AC(q0);
    if (v0 != 0) {
        if ((*(const unsigned int *)(p0 + 0x44) & 0x10) != 0) {
            return 1;
        } else {
            sub_7D5458(q0);
            unsigned char v1 = *(const unsigned char *)(p0 + 0xE6);
            sub_7D53AC(q0);
            if (v1 == 0) {
                return 0;
            } else {
                return 1;
            }
        }
    } else {
        return 0;
    }
}
