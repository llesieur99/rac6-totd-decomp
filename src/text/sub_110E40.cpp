/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_110E40`
 * Address  : 0x00110E40 (disc)
 * Extent   : 0x00110E40 .. 0x00111000 (448 bytes, 112 instructions)
 * Callee   : `sub_CC940`, at 0x000CC940 (disc)
 * Callee   : `sub_CC990`, at 0x000CC990 (disc)
 * Callee   : `sub_1912E8`, at 0x001912E8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008915D4, 0x008915D8, 0x008915DC, 0x008915E0, 0x008915E4,
 *            0x008915E8, 0x008915EC, 0x008915F0, 0x008915F4, 0x008915F8,
 *            0x008915FC (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 *
 *     python tools/verify_bodies.py --disc-only sub_110E40.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

typedef struct { float x,y,z; } Triple;
typedef struct { char pad[452]; Triple first; char gap[4]; Triple second; } Mover;
typedef struct Unit Unit;
struct Table { char pad[116]; void (*set)(Unit *,int); };
struct Unit {
    struct Table *table;
    char pad4[596]; unsigned long long target;
    char pad608[752]; Mover *mover;
    char pad1364[68]; struct Pair { Triple first, second; } saved;
    int enabled;
};
typedef struct {
    char pad[40]; unsigned long long target;
    char gap[4]; float scale, time, f60, delay;
    char pad68[4];
} Track;
typedef struct {
    char pad[16]; Unit *unit; char gap[4]; Track track;
    int state; float timer; unsigned char flag;
} Action;
static inline void set(Triple *p, float x, float y, float z)
{
    p->x = x;
    p->y = y;
    p->z = z;
}
static inline void reset(Unit *u)
{
    Unit::Pair *v = &u->saved;
    u->enabled = 1;
    if (u->mover) {
        set(&u->mover->first,v->first.x,v->first.y,v->first.z);
        set(&u->mover->second,v->second.x,v->second.y,v->second.z);
    }
    u->table->set(u,1);
}
extern unsigned g_106755B0;
extern "C" void sub_CC940(Track *,Mover *,float,float,float);
extern "C" void sub_CC990(Track *);
extern "C" float sub_1912E8(Unit *);
extern "C" void sub_110E40(Action *a)
{
    Track *t;
    Mover *m;
    reset(a->unit);
    t = &a->track;
    sub_CC940(t,a->unit->mover,0,1,.05f);
    t->target = a->unit->target;
    t->scale = 1;
    t->time = .1f;
    g_106755B0 = (g_106755B0*214013u + 2531011u)>>1;
    t->delay = (g_106755B0 >> 7)*(1.f/16777216.f)*.75f;
    sub_CC990(t);
    m = a->unit->mover;
    set(&m->first,10,10,6);
    set(&m->second,12.566371f,12.566371f,.87266463f);
    a->timer = sub_1912E8(a->unit);
    a->state = 0;
    a->flag = 0;
}
