/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Store a vector repeatedly at a byte stride. The vector accesses assume
 * aligned destinations. A zero count performs no store. The value is loaded
 * through the TOC.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x0048E878
 * Extent   : 0x0048E878 .. 0x0048E8B0 (56 bytes)
 * Package  : not claimed
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x008A6ABC (disc)
 * Global   : `g_10027710`, at 0x10027710 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * The extent includes four bytes of assembler alignment after the body.
 * Compare the complete linked section at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_48E878.c
 *
 * Names and original types are hypotheses. See docs/LIFTING.md for
 * the structural evidence, placement checks and negative controls.
 */

extern const vector unsigned int g_10027710;

void sub_48E878(char *p, unsigned int count, int stride)
{
    unsigned int i;
    for (i = 0; i < count; ++i) {
        *(vector unsigned int *)p = g_10027710;
        p += stride;
    }
}
