/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Count the prefix made up of characters in the set. A hit advances the
 * outer loop. Exhausting the inner loop ends the scan.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x00828840
 * Extent   : 0x00828840 .. 0x008288C0 (128 bytes)
 * Package  : NPUA80965 v01.00, at 0x00853D40 .. 0x00853DC0
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4
 *
 * Compare the complete linked section at each claimed placement.
 *     python tools/verify_bodies.py sub_828840.c
 *
 * Names and original types are hypotheses. See docs/LIFTING.md for
 * the structural evidence, placement checks and negative controls.
 */

unsigned int sub_828840(const char *text, const char *set)
{
    const char *p, *q;
    for (p = text; *p; ++p) {
        for (q = set; ; ++q) {
            if (!*q)
                return p - text;
            if (*p == *q)
                break;
        }
    }
    return p - text;
}
