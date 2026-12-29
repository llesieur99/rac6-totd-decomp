/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Applies the object's reaction around the unit its handle at 0x744 names.
 * Names and layouts are provisional.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_4F610`
 * Address  : 0x0004F610 (disc)
 * Extent   : 0x0004F610 .. 0x0004F750 (320 bytes, 80 instructions)
 * Callee   : `sub_11690`, at 0x00011690 (disc)
 * Callee   : `sub_BBAE8`, at 0x000BBAE8 (disc)
 * Callee   : `sub_BBB78`, at 0x000BBB78 (disc)
 * Callee   : `sub_BB9D8`, at 0x000BB9D8 (disc)
 * Callee   : `sub_B9DF8`, at 0x000B9DF8 (disc)
 * Callee   : `sub_11960`, at 0x00011960 (disc)
 * Global   : `g_101B9EE8`, at 0x101B9EE8 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A144, 0x0088A16C, 0x0088A174, 0x0088A1E8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_4F610.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "node.h"

struct Query;
struct Reaction { char pad[44]; };
struct Moby { char pad_0[0x90]; unsigned group; };
struct Settings { char pad_0[0xDD8]; float damage; };
struct Self {
    char pad_0[0x14];
    Moby *moby;
    char pad_18[0x72c];
    unsigned key;
};

extern "C" {
extern Settings g_101B9EE8;
extern void sub_11690(Query *, int, int, int);
extern void sub_11960(Query *);
extern void sub_BBAE8(Reaction *);
extern void sub_BBB78(Reaction *, Moby *, int);
extern void sub_BB9D8(Reaction *, float, int, int, int, float);
extern void sub_B9DF8(Vec *, float, Query *, Reaction *);
}

struct Source { Moby *moby; unsigned group; };
struct Query {
    char pad_0[16];
    Source source;
    char pad_18[16];
    Query() { sub_11690(this, 7, 0, 0); }
    ~Query() { sub_11960(this); }
};

static inline void set_source(Query &q, Moby *m)
{
    Source s = { m, m->group };
    q.source = s;
}

extern "C"
void sub_4F610(Self *self)
{
    Query query;
    set_source(query, self->moby);
    float damage = g_101B9EE8.damage;
    Reaction reaction;
    sub_BBAE8(&reaction);
    sub_BBB78(&reaction, self->moby, 1);
    sub_BB9D8(&reaction, damage, 0x20000, 0, 4, 0.0f);
    sub_B9DF8(&lookup(self->key)->pos, 3.0f, &query, &reaction);
}
