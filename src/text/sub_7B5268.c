/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls `sub_81E9B8` and `sub_6D8EE0`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007B5268
 * Extent   : 0x007B5268 .. 0x007B52F8 (144 bytes, 36 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6D8EE0`, at 0x006D8EE0 (disc)
 * Callee   : `sub_81E9B8`, at 0x0081E9B8 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 144 bytes at
 *            0x007B5268 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, linked at the measured address with the callees at their
 * retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7B5268.c
 *     disc: match: 144 bytes at 0x7B5268
 *
 * What the code does
 * ------------------
 * It calls `sub_81E9B8`. It tests
 * `r0 <= *(const unsigned int *)(p0 + 0xE4)`: when it holds, it returns
 * `0`; otherwise it calls `sub_6D8EE0` and tests again. It returns an
 * `int`.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_6D8EE0` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_6D8EE0`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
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
 * * The name.  `sub_7B5268` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char *sub_6D8EE0(unsigned int, char *, unsigned int);
extern unsigned int sub_81E9B8(int);

int sub_7B5268(char *p0, int p1)
{
    unsigned int r0 = sub_81E9B8(p1);
    if (r0 <= *(const unsigned int *)(p0 + 0xE4)) {
        return 0;
    } else {
        char *r1 =
            sub_6D8EE0(*(const unsigned int *)(p0 + 0xE0),
                       ((r0 - *(const unsigned int *)(p0 + 0xE4)) + p1),
                       *(const unsigned int *)(p0 + 0xE4));
        if (r1 == 0) {
            return 1;
        } else {
            return 0;
        }
    }
}
