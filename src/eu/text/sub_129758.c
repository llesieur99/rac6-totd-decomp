/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_129758`
 * Address  : 0x00129758 (disc)
 * Extent   : 0x00129758 .. 0x00129A18 (704 bytes, 176 instructions)
 * Includes section alignment nop at 0x129A14.
 * Callee   : `sub_12830`, at 0x00012830 (disc)
 * Callee   : `sub_CA550`, at 0x000CA550 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_CB3A8`, at 0x000CB3A8 (disc)
 * Callee   : `sub_C11B0`, at 0x000C11B0 (disc)
 * Callee   : `sub_C2A28`, at 0x000C2A28 (disc)
 * Callee   : `sub_C2D30`, at 0x000C2D30 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * Global   : `g_10723AD4`, at 0x10723AD4 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891E00, 0x00891E04, 0x00891E08, 0x00891E0C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 */
#include "actor.h"
typedef struct { char pad[4];Entry *entry;char gap[8];Unit *unit;char gap2[12];Vec target;} Action;
typedef struct {char pad[48];Vec pos;char rest[80];} Point;
typedef struct {char pad[10];unsigned short value;char rest[4];} Route;
extern Point *g_10723AC0;
extern Route *g_10723AD4;
extern Entry *sub_12830(Word);
extern Word sub_CA550(Unit *,Unit *);
extern void sub_C11B0(Unit *,Handle);
extern Vec sub_13310(Handle *),sub_C2A28(Entry *,Vec *),sub_C2D30(Route *,Vec *,Vec *);
extern int sub_CB3A8(Unit *,Unit *,Vec);
static inline Entry *find(Word id)
{
    Word i=id&65535;
    if(i>g_1064FC80.last)return 0;
    Entry *e=&g_1064FC80.entries[i];
    int mask=(int)((e->id-id)|(id-e->id))>>31;
    return (Entry *)((Word)e&~mask);
}
unsigned int sub_129758(Action *a)
{
    Vec p;
    Entry *e=sub_12830(*(Word *)((char *)a->unit+1336));
    if(e && e->unit){
        Entry *t=find(sub_CA550(e->unit,a->unit));
        if(t){
            sub_C11B0(a->unit,*(Handle *)((char *)t+72));
            p=t->pos;
        }else p=sub_13310(&a->unit->handle);
    }else p=sub_13310(&a->unit->handle);
    e=sub_12830(*(Word *)((char *)a->unit+1340));
    if(e && e->unit){
        int i=sub_CB3A8(e->unit,a->unit,p);
        Point *point=i==-1?0:&g_10723AC0[i];
        a->target=point->pos;
        return 2;
    }
    int index=*(int *)((char *)a->unit+1284);
    if(index!=-1){
        Route *r=&g_10723AD4[index];
        a->target=sub_C2D30(r,&a->entry->pos,&p);
        Vec *v=&a->unit->entry->pos;
        float x=p.x-v->x,y=p.y-v->y,z=p.z-v->z;
        return x*x+y*y+z*z>4?r->value:1;
    }
    a->target=sub_C2A28(a->entry,&p);
    return 2;
}
