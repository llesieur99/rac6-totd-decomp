/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine that calls nothing.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1FE990`
 * Address  : 0x001FE990 (disc)
 * Extent   : 0x001FE990 .. 0x001FE9E8 (88 bytes, 22 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00895D9C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * Ratchet & Clank Future: Tools of Destruction (PS3, EUR BCES00052)
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
int sub_1FE990(float *p0, float f1, int *p2)
{
    float v0 = *p0;
    if ((v0 >= 0.0f && f1 < 0.0f) || (v0 < 0.0f && f1 > 0.0f)) {
        *p2 += 1;
        *p0 = f1;
        return 1;
    }
    return 0;
}
}
