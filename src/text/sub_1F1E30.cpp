/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine that calls nothing.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1F1E30`
 * Address  : 0x001F1E30 (disc)
 * Extent   : 0x001F1E30 .. 0x001F1EB0 (128 bytes, 32 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008958CC, 0x008958D0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -ffunction-sections -fno-exceptions
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
int sub_1F1E30(char *p0, int p1)
{
    char *q = p0 + 0x12F0;
    if (p1 != 0 || (*(float *)(q + 0x44) < -0.15f && *(float *)(q + 0x3C) > 1.2f)) {
        char *v0 = *(char *const *)p0;
        char *v1 = *(char *const *)(v0 + 0x7C);
        return ((unsigned char (*)(char *, int))v1)(p0, 471);
    }
    return 0;
}
}
