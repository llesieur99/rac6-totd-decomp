/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Return the signed quotient and remainder as two words. The multiply uses
 * the quotient field that the function returns.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x0082E4B0
 * Extent   : 0x0082E4B0 .. 0x0082E4D0 (32 bytes)
 * Package  : NPUA80965 v01.00, at 0x008599B0 .. 0x008599D0
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4
 *
 * Compare the complete linked section at each claimed placement.
 *     python tools/verify_bodies.py sub_82E4B0.c
 *
 * Names and original types are hypotheses. See docs/LIFTING.md for
 * the structural evidence, placement checks and negative controls.
 */

struct sub_82E4B0_result {
    int quotient;
    int remainder;
};

struct sub_82E4B0_result sub_82E4B0(int dividend, int divisor)
{
    struct sub_82E4B0_result result;
    result.quotient = dividend / divisor;
    result.remainder = dividend - result.quotient * divisor;
    return result;
}
