/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor with four tests: it returns a value it reads or computes.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007E6EE8
 * Extent   : 0x007E6EE8 .. 0x007E7000 (280 bytes, 70 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 280 bytes at
 *            0x007E6EE8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7E6EE8.c
 *     disc: match: 280 bytes at 0x7E6EE8
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it tests again; otherwise it
 * returns `0`. It returns an `int`.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * What is still a hypothesis
 * --------------------------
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
 * * The name.  `sub_7E6EE8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

int sub_7E6EE8(char *p0)
{
    if (*(const unsigned int *)(p0 + 0x4) > 0x30
            && *(const unsigned int *)((*(char *const *)p0)
            + 0x20) == -0x3F213F22
            && (*(const unsigned int *)((*(char *const *)p0))
            & 0xFE0001FF) == 0x42000002
            && (*(const unsigned int *)((*(char *const *)p0) + 0x4)
            & 0xFE0001FF) == 0x42000082
            && (*(const unsigned int *)((*(char *const *)p0) + 0x8)
            & 0xFE0001FF) == 0x42000102
            && (*(const unsigned int *)((*(char *const *)p0) + 0xC)
            & 0xFE0001FF) == 0x42000182) {
        if ((*(const unsigned int *)((*(char *const *)p0)) & 0x1FFFE00) == 0
                && (*(const unsigned int *)((*(char *const *)p0) + 0x4)
                & 0x1FFFE00) == 0
                && (*(const unsigned int *)((*(char *const *)p0) + 0x8)
                & 0x1FFFE00) == 0
                && (*(const unsigned int *)((*(char *const *)p0) + 0xC)
                & 0x1FFFE00) == 0) {
            return 0;
        } else {
            if ((*(const unsigned int *)((*(char *const *)p0) + 0x2C)
                    & 0x7FFFFFFF) == 4
                            && (*(const unsigned int *)((*(char *const *)p0)
                            + 0x14) & 0xF) == 0) {
                if ((*(const unsigned int *)((*(char *const *)p0) + 0x18)
                        & 0xF) != 0) {
                    return (unsigned char)0;
                } else {
                    return (unsigned char)1;
                }
            } else {
                return 0;
            }
        }
    } else {
        return 0;
    }
}
