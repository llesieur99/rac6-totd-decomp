/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine that calls nothing.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1E1870`
 * Address  : 0x001E1870 (disc)
 * Extent   : 0x001E1870 .. 0x001E1884 (20 bytes, 5 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
struct sub_1E1870_item {
    char pad_0[0x58];
};

struct sub_1E1870_s {
    char pad_0[0x8];
    struct sub_1E1870_item f_8[1];
};

struct sub_1E1870_item *sub_1E1870(struct sub_1E1870_s *p0, int p1)
{
    return &p0->f_8[p1];
}
}
