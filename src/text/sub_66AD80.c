/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor with a switch and six tests: it returns a value it reads or
 * computes.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0066AD80
 * Extent   : 0x0066AD80 .. 0x0066AE60 (224 bytes, 56 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 224 bytes at
 *            0x0066AD80 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_66AD80.c
 *     disc: match: 224 bytes at 0x66AD80
 *
 * What the code does
 * ------------------
 * It tests `p1 > 0`: when it holds, it tests again and moves its
 * variables on; otherwise it tests again. It tests `x0 != 0`: when it
 * holds, it tests again and returns `rv0`; otherwise it returns `0`. It
 * returns an `int`.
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_66AD80_s0`, `struct sub_66AD80_s1`,
 *   `struct sub_66AD80_s2` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The result.  A variable holds the value each side gives, and one
 *   `return` hands it on: on the disc, the sides' values meet before the
 *   return.
 * * The name.  `sub_66AD80` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_66AD80_s0;
struct sub_66AD80_s1;
struct sub_66AD80_s2;
struct sub_66AD80_s0 {
    char pad_0[0x4];
    struct sub_66AD80_s1 *f_4;
};
struct sub_66AD80_s1 {
    char pad_0[0x7];
    unsigned char f_7;
};
struct sub_66AD80_s2 {
    char pad_0[0x8];
    unsigned int f_8;
    char *f_c;
    char *f_10;
};

int sub_66AD80(struct sub_66AD80_s2 *p0, int p1)
{
    char *x0;
    char *x1;
    if (p1 > 0) {
        x1 = (((p1 << 3) + p0->f_c) - 8);
        x0 = (((p1 << 3) + p0->f_c) - 8);
        if (p0->f_8 <= (((p1 << 3) + p0->f_c) - 8)) {
            return 0;
        }
    } else {
        if (p1 > -0x2710) {
            x0 = ((p1 << 3) + p0->f_8);
            x1 = ((p1 << 3) + p0->f_8);
        } else {
            switch (p1) {
            case -10001:
                x0 = ((char *)p0 + 0x40);
                x1 = ((char *)p0 + 0x40);
                break;
            case -10000: {
                char *v0 = p0->f_10;
                x0 = (v0 + 0x2C);
                x1 = (v0 + 0x2C);
                break;
            }
            default: {
                char *v1 = p0->f_c;
                struct sub_66AD80_s0 *q0 = (struct sub_66AD80_s0 *)(v1 - 0x8);
                struct sub_66AD80_s1 *v2 = q0->f_4;
                if (v2->f_7 < (-0x2711 - p1)) {
                    return 0;
                } else {
                    x0 = ((((-0x2711 - p1) << 3) + (char *)v2) + 8);
                    x1 = ((((-0x2711 - p1) << 3) + (char *)v2) + 8);
                }
                break;
            }
            }
        }
    }
    if (x0 != 0) {
        unsigned long long rv0;
        if (*(const unsigned int *)x1 != 7) {
            rv0 = (*(const unsigned int *)x1 == 2);
        } else {
            rv0 = 1;
        }
        return rv0;
    } else {
        return 0;
    }
}
