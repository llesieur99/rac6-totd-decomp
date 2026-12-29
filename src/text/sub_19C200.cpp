/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine that calls nothing.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_19C200`
 * Address  : 0x0019C200 (disc)
 * Extent   : 0x0019C200 .. 0x0019C25C (92 bytes, 23 instructions)
 * Global   : `g_10675410`, at 0x10675410 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893EF4, 0x00893EF8, 0x00893EFC, 0x00893F00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) Vec;
typedef struct { char gap[3504]; Vec a,b,c; char pad[52]; int state; } Actor;
extern Vec g_10675410;

void sub_19C200(Actor *p)
{
    p->a = g_10675410;
    p->b.x = -6.0f;
    p->b = g_10675410;
    p->b.x = 0.4f;
    p->b.y = 0.2f;
    p->c = g_10675410;
    p->state = 0;
}
}
