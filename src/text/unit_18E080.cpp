/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: one calls the other as a routine of
 * its own file, and the compiler makes the call so only when it has both.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_18E080`
 * Address  : 0x0018E080 (disc)
 * Extent   : 0x0018E080 .. 0x0018E144 (196 bytes, 49 instructions)
 * Symbol   : `sub_18E5D8`
 * Address  : 0x0018E5D8 (disc)
 * Extent   : 0x0018E5D8 .. 0x0018E748 (368 bytes, 92 instructions)
 * Callee   : `sub_10550`, at 0x00010550 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_113F0`, at 0x000113F0 (disc)
 * Callee   : `sub_13DE0`, at 0x00013DE0 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_BF230`, at 0x000BF230 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893988, 0x00893998, 0x008939F4, 0x008939F8, 0x008939FC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * The two were matched on the European disc, BCES00052 v01.00, and have
 * the disc's addresses here; the gate has not been run on them on the
 * US disc.
 * The names, the types and the layouts are inferences.
 */

#include "actor.h"

extern "C" {
typedef struct {
    int id;
    int f_4, f_8, f_c, f_10;
    float f_14;
    int f_18, f_1c, f_20;
} Params;
typedef struct {
    char pad[16];
    int kind;
    Params *params;
    int f_18, f_1c;
} Request;

extern void sub_13DE0(void *, Request *, int);
extern bool sub_BEE48(Unit *, int, int);

static inline bool activate(Unit *o, int id)
{
    int action = o->table->select(o, id);
    return sub_BEE48(o, action, 1);
}

int sub_18E080(Unit *o)
{
    Request r;
    Params p;

    p.id = 11;
    p.f_4 = 0;
    p.f_8 = 0;
    p.f_c = 0;
    p.f_10 = 0;
    p.f_14 = 56.0f;
    p.f_18 = 0;
    p.f_1c = 0;
    p.f_20 = 0;
    r.kind = 5;
    r.params = &p;
    sub_13DE0(o->channel, &r, 761);
    return activate(o, 22);
}
}

extern "C" {
typedef struct { char pad[48]; Handle handle; char gap[12]; float value; } Info;
extern void *sub_10550(void *);
extern int sub_113F0(void *);
extern unsigned char sub_11190(Handle *);
extern void sub_BF230(Unit *);

void sub_18E5D8(Unit *u)
{
    if (sub_113F0(sub_10550((char *)u+84))==1427) {
        Handle *h=&u->handle;
        if (h && sub_11190(h)) {
            Entry *e=lookup(u->ref);
            if (e && e->unit) {
                Unit *other=e->unit;
                State *s=other->table->get(other,218);
                if (s) {
                    Info *i=(Info *)((char *)s+464);
                    if (*(Handle *)((char *)u->entry+72)==i->handle && i->value>0.f)
                        sub_18E080(u);
                }
            }
        }
    }
    sub_BF230(u);
}
}
