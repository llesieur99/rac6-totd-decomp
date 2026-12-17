/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Write sixteen lower-case hexadecimal digits, most significant first. No
 * string terminator is added.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x00828498
 * Extent   : 0x00828498 .. 0x008284E0 (72 bytes)
 * Package  : NPUA80965 v01.00, at 0x00853998 .. 0x008539E0
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4
 *
 * The extent includes four bytes of assembler alignment after the body.
 * Compare the complete linked section at each claimed placement.
 *     python tools/verify_bodies.py sub_828498.c
 *
 * Names and original types are hypotheses. See docs/LIFTING.md for
 * the structural evidence, placement checks and negative controls.
 */

char *sub_828498(unsigned long long value, char *out)
{
    int i;
    for (i = 15; i >= 0; --i) {
        unsigned int digit = value & 15;
        out[i] = digit < 10 ? digit + 48 : digit + 87;
        value >>= 4;
    }
    return out;
}
