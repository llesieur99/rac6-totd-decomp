/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine that calls nothing.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1D3970`
 * Address  : 0x001D3970 (disc)
 * Extent   : 0x001D3970 .. 0x001D39AC (60 bytes, 15 instructions)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00895040 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections -fno-exceptions
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
struct sub_1D3970_s0 {
    char pad_0[0xB4];
    float f_b4;
};

extern struct sub_1D3970_s0 g_10731D00[];

void sub_1D3970(char *p0)
{
    char *q0 = p0 + 0x5c;
    unsigned int v = *(const unsigned int *)q0;
    if (v == 4)
        return;
    if (v == 3)
        return;
    *(unsigned int *)q0 = 3;
    *(unsigned char *)(q0 + 0x8) = 1;
    *(float *)(q0 + 0x4) = g_10731D00->f_b4;
}
}
