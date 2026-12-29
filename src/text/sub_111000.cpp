/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of seven calls and eight branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_111000`
 * Address  : 0x00111000 (disc)
 * Extent   : 0x00111000 .. 0x001111D8 (472 bytes, 118 instructions)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_CCA10`, at 0x000CCA10 (disc)
 * Callee   : `sub_190ED8`, at 0x00190ED8 (disc)
 * Callee   : `sub_191218`, at 0x00191218 (disc)
 * Callee   : `sub_191280`, at 0x00191280 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008915D4, 0x008915FC, 0x00891600, 0x00891604 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 *
 *     python tools/verify_bodies.py --disc-only sub_111000.cpp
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
extern char g_10731DA0[];
extern "C" bool sub_14000(void *,float *,float);
extern "C" void sub_191280(Unit *);
extern "C" void sub_190ED8(Unit *,int);
extern "C" void sub_CCA10(Track *);
extern "C" float sub_191218(Unit *);
extern "C" void sub_111000(Action *a)
{
    Unit *u;
    sub_14000(g_10731DA0,&a->timer,1);
    switch (a->state) {
    case 0:
        if (a->timer <= 0) {
            a->state = 1;
            u = a->unit;
            sub_191280(u);
            sub_190ED8(u,1);
            a->timer = 4;
        }
        break;
    case 1:
        sub_CCA10(&a->track);
        if (a->timer <= 0 || a->flag) {
            a->state = 2;
            u = a->unit;
            a->timer = sub_191218(u);
            sub_190ED8(u,0);
            reset(a->unit);
        }
        break;
    case 2:
        if (a->timer <= 0) a->state = 3;
        break;
    }
}
