/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_12B9B8`
 * Address  : 0x0012B9B8 (disc)
 * Extent   : 0x0012B9B8 .. 0x0012BAB4 (252 bytes, 63 instructions)
 * Callee   : `sub_10F50`, at 0x00010F50 (disc)
 * Callee   : `sub_10770`, at 0x00010770 (disc)
 * Callee   : `sub_12980`, at 0x00012980 (disc)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891E5C, 0x00891E60 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 */
#include "actor.h"
#include "render_refresh.h"
typedef struct {char pad[16];Unit *unit;char gap[20620];Word field;} Action;
extern void sub_10F50(Word),sub_103E0(Word *,int);
void sub_12B9B8(Action *a)
{
    sub_10F50(a->unit->entry->id);
    refresh(a->unit);
    Unit *u=a->unit;
    u->f550=(Word)((char *)u+1472);
    float *m=(float *)a->unit->f550;
    m[133]=-25;
    m[134]=-50;
    *((unsigned char *)a->unit+1216)=1;
    sub_103E0(&a->field,0);
}
