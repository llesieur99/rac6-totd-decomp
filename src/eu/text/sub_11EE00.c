/*
 * Target   : EU (BCES00052)
 * Address  : 0x0011EE00 (disc)
 * Extent   : 0x0011EE00 .. 0x0011EF04 (260 bytes, 65 instructions)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_11840`, at 0x00011840 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891A18, 0x00891A20, 0x00891A3C, 0x00891A40 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"

typedef struct { char pad0[8]; Word length; } ClipInfo;
typedef struct {
    char head[4];
    Entry *node;
    char pad8[16];
    unsigned char f24;
    Word length;
    int first, second;
    char pad28[4];
    float rate;
    unsigned char active, f49, f50;
} Action;

extern int sub_10DC0(Entry *);
extern int sub_11840(Entry *, int, int);
extern void sub_11230(Entry *, Clip *, float, float, float);
extern const ClipInfo *sub_13670(Clip *);

void sub_11EE00(Action *a)
{
    int current = sub_10DC0(a->node);
    int index = sub_11840(a->node, 1, 0);
    if (current != index)
        sub_11230(a->node, &a->node->model->clips[index], 0.0f, 1.0f, 0.3f);
    a->first = sub_11840(a->node, 7, 0);
    a->length = sub_13670(&a->node->model->clips[a->first])->length;
    a->second = sub_11840(a->node, 31, 0);
    a->rate = 2.0f;
    a->f50 = 0;
    a->f49 = 0;
    a->f24 = 0;
    a->active = 1;
}
