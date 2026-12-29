/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and 23 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_CBCC8`
 * Address  : 0x000CBCC8
 * Extent   : 0x000CBCC8 .. 0x000CC090 (968 bytes, 242 instructions)
 * Callee   : `sub_12AE0`, at 0x00012AE0 (disc)
 * Callee   : `sub_CC630`, at 0x000CC630 (disc)
 * Callee   : `sub_CC698`, at 0x000CC698 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10724B24`, at 0x10724B24 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890424, 0x00890428, 0x0089042C, 0x00890430, 0x00890434,
 *            0x00890438 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_CBCC8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "duel.h"
extern "C" Members *g_10724B24;
extern "C" void sub_12AE0(unsigned short, unsigned **);
struct Turn { float f_0; bool f_4; float f_8; };

static inline float square_distance(const Vec &a, const Vec &b)
{
    float dx = a.x - b.x, dy = a.y - b.y, dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
}
static inline bool ready(Duel *p, Turn *t, unsigned i)
{
    return !p->strict || t->f_8 >= p->strength[i];
}
static inline Node *target(Bearer *b) { return lookup(key_of(b->handle)); }

/* The one of the nodes a party faces that is farthest from its own. */
static inline Node *farthest(Party &q, Node *n, float &far)
{
    Node *last = 0;
    if (n) {
        for (unsigned j = 0; j < q.limit; j++) {
            Node *m = lookup(key_of(q.others[j]));
            if (m) {
                float d = square_distance(n->pos, m->pos);
                if (d > far) {
                    far = d;
                    last = m;
                }
            }
        }
    }
    return last;
}

/* Changes the farthest node a party faces for a nearer one of the group. */
extern "C" void sub_CBCC8(Duel *p, unsigned i);
extern "C" void sub_CBCC8(Duel *p, unsigned i)
{
    Party &q = p->parties[i];
    Node *n = lookup(key_of(q.self));
    float far = 0.0f;
    Node *last = farthest(q, n, far);
    if (last) {
        Members *m = p->group != -1 ? &g_10724B24[p->group] : 0;
        unsigned *ids;
        sub_12AE0(p->group, &ids);
        Node *first = 0;
        float near = 1.8446744073709552e19f;
        for (unsigned j = 0; j < m->count; j++) {
            Node *c = lookup(ids[j]);
            if (c) {
                Bearer *b = (Bearer *)c->unit;
                Turn *t = (Turn *)&b->f_540;
                if (ready(p, t, i)) {
                    if (target(b) == n) {
                        float d = square_distance(n->pos, c->pos);
                        if (d < near && !t->f_4) {
                            near = d;
                            first = c;
                        }
                    }
                }
            }
        }
        if (first && last != first && far > near) {
            sub_CC630(&q, last);
            sub_CC698(&q, first);
        }
    }
}
