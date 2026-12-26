/*
 * Target   : EU (BCES00052)
 * Address  : 0x001016F8 (disc)
 * Extent   : 0x001016F8 .. 0x001017B0 (184 bytes, 46 instructions)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Callee   : `sub_12860`, at 0x00012860 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891160, 0x00891178 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct { unsigned state; float start; unsigned char changed; } Timer;
extern struct { char pad[180]; float time; } g_10731D00;
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec pad,axis,forward,pos; char gap[40]; unsigned flags; } Entry;
typedef struct { char pad[84]; char key[96]; unsigned flags; char gap[416]; char target; } Unit;
typedef struct { int pad; Entry *entry; int unused[2]; Unit *unit; Timer timer; float value; } Action;

static inline void change(Timer *p,unsigned state)
{
    p->state=state;
    p->changed=1;
    p->start=g_10731D00.time;
}
extern int sub_12860(void *);

void sub_1016F8(Action *a)
{
    if (sub_12860(a->unit->key)==-1) {
        a->entry->flags|=0x4000000;
        change(&a->timer,1);
    } else {
        change(&a->timer,0);
    }
    a->value=-1;
}
