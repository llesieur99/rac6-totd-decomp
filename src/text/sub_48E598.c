/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Store a vector repeatedly at a byte stride. The vector accesses assume
 * aligned destinations. A zero count performs no store. The value is a
 * vector argument occupying two parameter slots.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Address  : 0x0048E598
 * Extent   : 0x0048E598 .. 0x0048E5C8 (48 bytes)
 * Package  : not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 * The extent includes four bytes of assembler alignment after the body.
 * Compare the complete linked section at each claimed placement.
 *     python tools/verify_bodies.py --disc-only sub_48E598.c
 *
 * Names and original types are hypotheses. See docs/LIFTING.md for
 * the structural evidence, placement checks and negative controls.
 */

void sub_48E598(char *p, unsigned int count, vector unsigned int value,
                int stride)
{
    unsigned int i;
    for (i = 0; i < count; ++i) {
        *(vector unsigned int *)p = value;
        p += stride;
    }
}
