/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Count the prefix containing no character in the supplied set. A hit
 * leaves both scans. An empty set accepts the entire string.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x0081E8D8
 * Extent   : 0x0081E8D8 .. 0x0081E958 (128 bytes)
 * Package  : NPUA80965 v01.00, at 0x0084A000 .. 0x0084A080
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4
 *
 * The extent includes four bytes of assembler alignment after the body.
 * Compare the complete linked section at each claimed placement.
 *     python tools/verify_bodies.py sub_81E8D8.c
 *
 * Names and original types are hypotheses. See docs/LIFTING.md for
 * the structural evidence, placement checks and negative controls.
 */

unsigned int sub_81E8D8(const char *text, const char *set)
{
    const char *p, *q;
    for (p = text; *p; ++p) {
        for (q = set; *q; ++q)
            if (*p == *q)
                return p - text;
    }
    return p - text;
}
