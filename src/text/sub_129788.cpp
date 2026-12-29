/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Includes section alignment nop at 0x129A14.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_129788`
 * Address  : 0x00129788 (disc)
 * Extent   : 0x00129788 .. 0x00129A48 (704 bytes, 176 instructions)
 * Callee   : `sub_12830`, at 0x00012830 (disc)
 * Callee   : `sub_CA580`, at 0x000CA580 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_CB3D8`, at 0x000CB3D8 (disc)
 * Callee   : `sub_C11E0`, at 0x000C11E0 (disc)
 * Callee   : `sub_C2A58`, at 0x000C2A58 (disc)
 * Callee   : `sub_C2D60`, at 0x000C2D60 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * Global   : `g_10723AD4`, at 0x10723AD4 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891E00, 0x00891E04, 0x00891E08, 0x00891E0C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 *
 *     python tools/verify_bodies.py --disc-only sub_129788.cpp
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

#include "actor.h"
typedef struct { char pad[4];Entry *entry;char gap[8];Unit *unit;char gap2[12];Vec target;} Action;
typedef struct {char pad[48];Vec pos;char rest[80];} Point;
typedef struct {char pad[10];unsigned short value;char rest[4];} Route;
extern Point *g_10723AC0;
extern Route *g_10723AD4;
extern "C" Entry *sub_12830(Word);
extern "C" Word sub_CA580(Unit *,Unit *);
extern "C" void sub_C11E0(Unit *,Handle);
extern "C" Vec sub_13310(Handle *),sub_C2A58(Entry *,Vec *),sub_C2D60(Route *,Vec *,Vec *);
extern "C" int sub_CB3D8(Unit *,Unit *,Vec);
static inline Entry *find(Word id)
{
    Word i=id&65535;
    if(i>g_1064FC80.last)return 0;
    Entry *e=&g_1064FC80.entries[i];
    int mask=(int)((e->id-id)|(id-e->id))>>31;
    return (Entry *)((Word)e&~mask);
}
extern "C" unsigned int sub_129788(Action *a)
{
    Vec p;
    Entry *e=sub_12830(*(Word *)((char *)a->unit+1336));
    if(e && e->unit){
        Entry *t=find(sub_CA580(e->unit,a->unit));
        if(t){
            sub_C11E0(a->unit,*(Handle *)((char *)t+72));
            p=t->pos;
        }else p=sub_13310(&a->unit->handle);
    }else p=sub_13310(&a->unit->handle);
    e=sub_12830(*(Word *)((char *)a->unit+1340));
    if(e && e->unit){
        int i=sub_CB3D8(e->unit,a->unit,p);
        Point *point=i==-1?0:&g_10723AC0[i];
        a->target=point->pos;
        return 2;
    }
    int index=*(int *)((char *)a->unit+1284);
    if(index!=-1){
        Route *r=&g_10723AD4[index];
        a->target=sub_C2D60(r,&a->entry->pos,&p);
        Vec *v=&a->unit->entry->pos;
        float x=p.x-v->x,y=p.y-v->y,z=p.z-v->z;
        return x*x+y*y+z*z>4?r->value:1;
    }
    a->target=sub_C2A58(a->entry,&p);
    return 2;
}
