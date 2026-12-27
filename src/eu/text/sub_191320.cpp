/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_191320`
 * Address  : 0x00191320 (disc)
 * Extent   : 0x00191320 .. 0x00191438 (280 bytes, 70 instructions)
 * Callee   : `sub_18F668`, at 0x0018F668 (disc)
 * Callee   : `sub_191028`, at 0x00191028 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_12C40`, at 0x00012C40 (disc)
 * Global   : `g_101D3D68`, at 0x101D3D68 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893A10, 0x00893A24, 0x00893A48 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */

extern "C" {
#include "actor.h"
}

struct Owner { char pad[20]; Entry *entry; char gap[2200]; unsigned flags; };
extern struct StatePair { float a,b; } g_101D3D68;
extern "C" {
void sub_18F668(Owner *) __attribute__((visibility("hidden")));
void sub_191028(Owner *) __attribute__((visibility("hidden")));
void sub_11230(Entry *,Clip *,float,float,float);
void sub_12C40(Entry *,int);
}
extern "C"
void sub_191320(Owner *p)
{
    if (p->flags & 256) {
        g_101D3D68.b=g_101D3D68.a=0.f;
        sub_18F668(p);
        sub_11230(p->entry,&p->entry->model->clips[10],0.f,1.f,0.05f);
        sub_12C40(p->entry,10);
    } else {
        g_101D3D68.b=g_101D3D68.a=0.f;
        sub_191028(p);
        sub_11230(p->entry,&p->entry->model->clips[11],0.f,1.f,0.05f);
        sub_12C40(p->entry,11);
    }
}
