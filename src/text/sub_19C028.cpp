/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine that calls nothing.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_19C028`
 * Address  : 0x0019C028 (disc)
 * Extent   : 0x0019C028 .. 0x0019C138 (272 bytes, 68 instructions)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893EE8, 0x00893EEC, 0x00893EF0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
extern unsigned g_106755B0;
typedef struct { char pad[3661]; signed char current,count; } Actor;

static inline unsigned random_value(void)
{
    return g_106755B0 = (g_106755B0*214013u + 2531011u)>>1;
}

bool sub_19C028(Actor *p)
{
    int next = random_value() % p->count;
    if (p->current == next && p->count > 1) {
        if ((random_value() >> 7)*(1.f/16777216.f) >= 0.5f) {
            if (++next >= p->count) next = 0;
        } else {
            if (--next < 0) next = p->count - 1;
        }
    }
    bool changed = p->current != next;
    p->current = next;
    return changed;
}
}
