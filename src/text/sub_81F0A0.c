/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Find the first input character present in the set. Return its position as
 * a pointer, or null on exhaustion.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x0081F0A0
 * Extent   : 0x0081F0A0 .. 0x0081F118 (120 bytes)
 * Package  : NPUA80965 v01.00, at 0x0084A7C8 .. 0x0084A840
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4
 *
 * The extent includes four bytes of assembler alignment after the body.
 * Compare the complete linked section at each claimed placement.
 *     python tools/verify_bodies.py sub_81F0A0.c
 *
 * Names and original types are hypotheses. See docs/LIFTING.md for
 * the structural evidence, placement checks and negative controls.
 */

char *sub_81F0A0(const char *text, const char *set)
{
    const char *p, *q;
    for (p = text; *p; ++p) {
        for (q = set; *q; ++q)
            if (*p == *q)
                return (char *)p;
    }
    return 0;
}
