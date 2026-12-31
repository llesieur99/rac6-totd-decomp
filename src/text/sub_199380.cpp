/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 4 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_199380`
 * Address  : 0x00199380 (disc)
 * Extent   : 0x00199380 .. 0x0019962C (684 bytes, 171 instructions)
 * Callee   : `sub_C0258`, at 0x000C0258 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00893DD4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections -falign-jumps=4 -falign-loops=4 -mhint=never -fno-exceptions
 *
 * The retail branches at +0x220 and +0x280 have no prediction hints.
 * Default alignment at the switch default and shared case 8 raises
 * section alignment to eight, padding 684 bytes to 688.
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
#include "actor.h"
static inline Vec vec_sub(const Vec *a, const Vec *b)
{
    Vec r;
    r.x = a->x - b->x;
    r.y = a->y - b->y;
    r.z = a->z - b->z;
    r.w = a->w - b->w;
    return r;
}
typedef struct { char pad[60]; unsigned char (*test)(Unit *); } Table;
extern int sub_C0258(Unit *,unsigned);
extern Vec sub_13310(Handle *);
extern Vec sub_11AC0(Vec *, Vec *);
extern float *sub_12960(void *,int);

int sub_199380(Unit *u, unsigned kind)
{
    switch (kind) {
    case 4:
        if (((int *)u)[317] != -1) return 661;
    case 8:
    case 13: {
        if (!((unsigned char *)u)[2128]) return 692;
        Vec target = sub_13310(&u->handle);
        Vec *p = &u->entry->pos;
        Vec axis, delta = vec_sub(&target,p);
        axis = ((Vec *)u->entry)[1];
        delta = sub_11AC0(&delta,&axis);
        if (!(delta.x*delta.x + delta.y*delta.y + delta.z*delta.z < 64))
            return 698;
    }
    case 12: return 637;
    case 18:
        if (((int *)u)[321] != -1) return 723;
    case 16: return 710;
    case 22: {
        float *p = sub_12960((char *)u+8,105);
        bool ready = ((Table *)u->table)->test(u) && p;
        if (ready && p[14] >= ((float *)u)[74]*.3f)
            return 408;
        return 516;
    }
    default: return sub_C0258(u,kind);
    }
}
}
