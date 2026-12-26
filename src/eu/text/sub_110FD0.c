/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_110FD0`
 * Address  : 0x00110FD0 (disc)
 * Extent   : 0x00110FD0 .. 0x001111A8 (472 bytes, 118 instructions)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_CC9E0`, at 0x000CC9E0 (disc)
 * Callee   : `sub_190EA8`, at 0x00190EA8 (disc)
 * Callee   : `sub_1911E8`, at 0x001911E8 (disc)
 * Callee   : `sub_191250`, at 0x00191250 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008915D4, 0x008915FC, 0x00891600, 0x00891604 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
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
    struct Pair *v = &u->saved;
    u->enabled = 1;
    if (u->mover) {
        set(&u->mover->first,v->first.x,v->first.y,v->first.z);
        set(&u->mover->second,v->second.x,v->second.y,v->second.z);
    }
    u->table->set(u,1);
}
extern char g_10731DA0[];
extern _Bool sub_14000(void *,float *,float);
extern void sub_191250(Unit *);
extern void sub_190EA8(Unit *,int);
extern void sub_CC9E0(Track *);
extern float sub_1911E8(Unit *);
void sub_110FD0(Action *a)
{
    Unit *u;
    sub_14000(g_10731DA0,&a->timer,1);
    switch (a->state) {
    case 0:
        if (a->timer <= 0) {
            a->state = 1;
            u = a->unit;
            sub_191250(u);
            sub_190EA8(u,1);
            a->timer = 4;
        }
        break;
    case 1:
        sub_CC9E0(&a->track);
        if (a->timer <= 0 || a->flag) {
            a->state = 2;
            u = a->unit;
            a->timer = sub_1911E8(u);
            sub_190EA8(u,0);
            reset(a->unit);
        }
        break;
    case 2:
        if (a->timer <= 0) a->state = 3;
        break;
    }
}
