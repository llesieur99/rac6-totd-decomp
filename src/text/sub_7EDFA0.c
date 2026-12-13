/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor with three tests: it returns a value it reads or computes.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007EDFA0
 * Extent   : 0x007EDFA0 .. 0x007EE008 (104 bytes, 26 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 104 bytes at
 *            0x007EDFA0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7EDFA0.c
 *     disc: match: 104 bytes at 0x7EDFA0
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it tests again; otherwise it
 * returns `0`. It returns an `unsigned int`.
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
 * * The flag.  `-frename-registers` is the file's: the leaf's values sit
 *   in the registers the renaming pass gives them, and the same source
 *   without the flag fails (docs/COMPILER.md, the link register).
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
 * * The name.  `sub_7EDFA0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

unsigned int sub_7EDFA0(char *p0, int p1)
{
    char *q0 = p0 - 0x1F4;
    if ((int)*(const unsigned int *)(q0 + 0x110) == 0) {
        char *v0 = *(char *const *)(q0 + 0x138);
        if ((unsigned int)((unsigned int)((*(const unsigned int *)(q0 + 0x13C)
                * 0x64) + 0x64) / (unsigned int)(v0 + 0x1)) <= 0x31) {
            return (~((unsigned int)((*(const unsigned int *)(q0 + 0x13C)
                    * 0x64) + 0x64) / (unsigned int)(v0 + 0x1)));
        } else {
            if ((int)*(const unsigned int *)(q0 + 0x334) == (int)p1) {
                return 0;
            } else {
                return (-0x80000000 - *(const unsigned int *)(q0 + 0x334));
            }
        }
    } else {
        return 0;
    }
}
