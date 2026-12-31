/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine that calls nothing.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_19BEF8`
 * Address  : 0x0019BEF8 (disc)
 * Extent   : 0x0019BEF8 .. 0x0019BF38 (64 bytes, 16 instructions)
 * Global   : `g_10723AC4`, at 0x10723AC4 (disc)
 * Global   : `g_10723AC8`, at 0x10723AC8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893EE0, 0x00893EE4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
typedef struct { char data[16]; } Path;
typedef struct { int count; } PathCount;
extern PathCount g_10723AC4;
extern Path *g_10723AC8;

static inline Path *path_at(int i)
{
    return i >= 0 && i < g_10723AC4.count ? &g_10723AC8[i] : 0;
}
typedef struct { char pad[3584]; int index; } Actor;

Path *sub_19BEF8(Actor *p)
{
    return path_at(p->index);
}
}
