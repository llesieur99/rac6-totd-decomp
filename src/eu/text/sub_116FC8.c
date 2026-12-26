/*
 * Target   : EU (BCES00052)
 * Address  : 0x00116FC8 (disc)
 * Extent   : 0x00116FC8 .. 0x001170CC (260 bytes, 65 instructions)
 * Callee   : `sub_116F98`, at 0x00116F98 (disc)
 * Callee   : `sub_116FC0`, at 0x00116FC0 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008917F0, 0x008917F4, 0x008917F8, 0x008917FC, 0x00891800 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct { unsigned state; float start; unsigned char changed; } Timer;
extern struct { char pad[180]; float time; } g_10731D00;
typedef struct { unsigned id; float a,b,c,d; unsigned index; float duration; } Params;
typedef struct { char pad[2220]; unsigned char value; } Part;
typedef struct { char pad[1360]; Part *part; } Unit;
typedef struct { char pad[16]; Unit *unit; Timer timer; unsigned id; float a,b,c,d; unsigned index; float duration; } Actor;
extern unsigned g_106755B0;
extern Part *sub_116FC0(Actor *) __attribute__((visibility("hidden")));
extern Params *sub_116F98(Actor *) __attribute__((visibility("hidden")));

void sub_116FC8(Actor *a)
{
    Params *p=sub_116F98(a);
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
    sub_116FC0(a)->value=1;
    Timer *t=&a->timer;
    t->state=0;
    t->changed=1;
    t->start=g_10731D00.time;
}
