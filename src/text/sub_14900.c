/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Address  : 0x00014900
 * Extent   : 0x00014900 .. 0x000149A0 (160 bytes, 40 instructions)
 * Callee   : `sub_11CC0`, at 0x00011CC0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *
 *     python tools/verify_bodies.py --disc-only sub_14900.c
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

extern char *sub_11CC0(char *, unsigned int);

char *sub_14900(char *p0, unsigned int p1)
{
    switch (p1) {
    case 111:
        return p0 + 0x150;
    case 161:
        return p0 + 0x100;
    case 227:
        return p0 + 0x114;
    case 1058:
        return *(char **)(p0 + 0x388);
    default:
        return sub_11CC0(p0, p1);
    }
}
