/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and 12 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C7558`
 * Address  : 0x000C7558
 * Extent   : 0x000C7558 .. 0x000C7858 (768 bytes, 192 instructions)
 * Callee   : `sub_BBAE8`, at 0x000BBAE8 (disc)
 * Callee   : `sub_BBB78`, at 0x000BBB78 (disc)
 * Callee   : `sub_BB9D8`, at 0x000BB9D8 (disc)
 * Callee   : `sub_BAE48`, at 0x000BAE48 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10027BE8`, at 0x10027BE8 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008902E0, 0x008902E4, 0x008902E8, 0x008902EC, 0x008902F0,
 *            0x008902F4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_C7558.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "actor.h"

struct ReactionState {
    int active;
    float amount;
};
struct Reaction {
    char padding[44];
};

extern "C" void sub_BBAE8(Reaction *);
extern "C" void sub_BBB78(Reaction *, Entry *, int);
extern "C" void sub_BB9D8(Reaction *, float, int, int, int, float);
extern "C" unsigned char sub_BAE48(Entry *, Reaction *, Vec, void *);

static inline Word key_of(const HandleRef &h) { return (g_10027BE0 & h.v) >> g_10027BC0; }
static inline Entry *entry_at(Word id)
{
    Word index = id & 0xffff;
    if (index > g_1064FC80.last)
        return 0;
    Entry *entry = &g_1064FC80.entries[index];
    int different = (int)((entry->id - id) | (id - entry->id)) >> 31;
    return (Entry *)((Word)entry & ~different);
}
static inline Entry *entry_of(const HandleRef &h) { return entry_at(key_of(h)); }
static inline bool given(const HandleRef &h) { return (h.v & g_10027BE8) != g_10027BF0; }

struct Targets {
    HandleRef h[3];
    /* The entry of the first handle that names one. */
    Entry *first() const
    {
        if (given(h[0]))
            return entry_of(h[0]);
        if (given(h[1]))
            return entry_of(h[1]);
        if (given(h[2]))
            return entry_of(h[2]);
        return 0;
    }
};
struct ReactionRequest {
    HandleRef source;
    unsigned int flags;
    char padding0c[4];
    Targets targets;
    char padding28[4];
    unsigned int kind;
};

static inline bool accepted(const ReactionRequest *r)
{
    if (r->kind & 1)
        return true;
    return (r->kind & 0x4000) != 0;
}
static inline Vec subtract(const Vec &a, const Vec &b)
{
    Vec d;
    d.x = a.x - b.x;
    d.y = a.y - b.y;
    d.z = a.z - b.z;
    d.w = a.w - b.w;
    return d;
}

extern "C" void sub_C7558(ReactionState *state, ReactionRequest *request);
/* Answers a request: the target reacts to its source, away from it. */
extern "C" void sub_C7558(ReactionState *state, ReactionRequest *request)
{
    if (state->active == 0)
        return;

    Entry *source = entry_of(request->source);
    switch (state->active) {
    case 1:
        if (accepted(request)) {
            if (state->amount > 0.0f) {
                Reaction reaction;
                sub_BBAE8(&reaction);
                sub_BBB78(&reaction, source, 1);
                sub_BB9D8(&reaction, state->amount, 1024, 0, 0, 0.0f);
                Entry *target = request->targets.first();
                sub_BAE48(target, &reaction, subtract(target->point, source->point), 0);
                request->flags |= 0x220;
            }
        } else if (request->kind == 1024) {
            request->flags |= 0x20;
        }
        break;
    }
}
