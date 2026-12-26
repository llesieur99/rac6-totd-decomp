/*
 * Target   : EU (BCES00052)
 * Address  : 0x00104C40 (disc)
 * Extent   : 0x00104C40 .. 0x00104D38 (248 bytes, 62 instructions)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Callee   : `sub_104C18`, at 0x00104C18 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891228, 0x0089122C, 0x00891230, 0x00891234, 0x00891238 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct { unsigned state; float start; unsigned char changed; } Timer;
extern struct { char pad[180]; float time; } g_10731D00;
typedef struct { unsigned id; float a,b,c,d; unsigned index; float duration; } Params;
typedef struct { char pad[464]; float value; } Part;
typedef struct { char pad[1360]; Part *part; } Unit;
typedef struct { char pad[16]; Unit *unit; Timer timer; unsigned id; float a,b,c,d; unsigned index; float duration; } Actor;
extern unsigned g_106755B0;
extern Params *sub_104C18(Actor *) __attribute__((visibility("hidden")));

void sub_104C40(Actor *a)
{
    Params *p=sub_104C18(a);
    a->id=p->id;
    a->a=p->a;
    a->b=p->b;
    a->c=p->c;
    a->d=p->d;
    a->index=p->index;
    a->duration=p->duration;
    float duration=a->duration;
    unsigned next=g_106755B0*214013u+2531011u;
    g_106755B0=next>>1;
    float low=duration*-0.1f;
    a->duration=duration+(low+((next>>8)*0x1p-24f)*(duration*0.1f-low));
    a->unit->part->value=0;
    Timer *t=&a->timer;
    t->state=0;
    t->changed=1;
    t->start=g_10731D00.time;
}
