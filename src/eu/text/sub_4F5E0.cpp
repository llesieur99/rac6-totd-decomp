/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_4F5E0`
 * Address  : 0x0004F5E0 (disc)
 * Extent   : 0x0004F5E0 .. 0x0004F720 (320 bytes, 80 instructions)
 * Callee   : `sub_11690`, at 0x00011690 (disc)
 * Callee   : `sub_BBAB8`, at 0x000BBAB8 (disc)
 * Callee   : `sub_BBB48`, at 0x000BBB48 (disc)
 * Callee   : `sub_BB9A8`, at 0x000BB9A8 (disc)
 * Callee   : `sub_B9DC8`, at 0x000B9DC8 (disc)
 * Callee   : `sub_11960`, at 0x00011960 (disc)
 * Global   : `g_101B9EE8`, at 0x101B9EE8 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A144, 0x0088A16C, 0x0088A174, 0x0088A1E8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 *
 * Applies the object's reaction around the unit its handle at 0x744 names.
 * Names and layouts are provisional.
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
extern void sub_BBAB8(Reaction *);
extern void sub_BBB48(Reaction *, Moby *, int);
extern void sub_BB9A8(Reaction *, float, int, int, int, float);
extern void sub_B9DC8(Vec *, float, Query *, Reaction *);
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
void sub_4F5E0(Self *self)
{
    Query query;
    set_source(query, self->moby);
    float damage = g_101B9EE8.damage;
    Reaction reaction;
    sub_BBAB8(&reaction);
    sub_BBB48(&reaction, self->moby, 1);
    sub_BB9A8(&reaction, damage, 0x20000, 0, 4, 0.0f);
    sub_B9DC8(&lookup(self->key)->pos, 3.0f, &query, &reaction);
}
