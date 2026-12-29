/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of nine calls and 11 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_E95A0`
 * Address  : 0x000E95A0 (disc)
 * Extent   : 0x000E95A0 .. 0x000E9908 (872 bytes, 218 instructions)
 * Callee   : `sub_13C70`, at 0x00013C70 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_BBAE8`, at 0x000BBAE8 (disc)
 * Callee   : `sub_BB9D8`, at 0x000BB9D8 (disc)
 * Callee   : `sub_BAE48`, at 0x000BAE48 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890B08, 0x00890B10, 0x00890B14, 0x00890B18,
 *            0x00890B1C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_E95A0.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "places.h"
struct Mover { char pad[176]; Tickets tickets; char gap[36]; Handle target; };
struct Source { char pad[1360]; Mover *mover; };
struct Frame { char pad[32]; Vec forward; };
struct Handler { void *table; Frame *node; char pad[8]; Source *unit; };
struct Reaction { int words[11]; };
extern "C" {
bool sub_13C10(Unit *, int);
void sub_BBAE8(Reaction *);
void sub_BB9D8(Reaction *, float, unsigned, int, int, float);
unsigned char sub_BAE48(Node *, Reaction *, Vec, void *);
}

static inline Vec negate(Vec v)
{
    Vec r = { -v.x, -v.y, -v.z, -v.w };
    return r;
}

static inline void react(Handler *h, Node *n)
{
    if (n && n->unit && sub_13C10(n->unit, 903)) {
        Reaction r;
        sub_BBAE8(&r);
        sub_BB9D8(&r, 1.0f, 2, 0, 0, 0.0f);
        sub_BAE48(n, &r, negate(h->node->forward), 0);
    }
}

extern "C"
void sub_E95A0(Handler *h)
{
    Mover *m = h->unit->mover;
    if (!m)
        return;
    for (Ticket *t = sub_13C70(&m->tickets); t; t = t->next)
        react(h, lookup(t->holder));
    react(h, lookup(key_of(m->target)));
}
