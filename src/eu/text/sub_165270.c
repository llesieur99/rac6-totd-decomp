/*
 * Target   : EU (BCES00052)
 * Address  : 0x00165270 (disc)
 * Extent   : 0x00165270 .. 0x00165328 (184 bytes, 46 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_164E70`, at 0x00164E70 (disc)
 * Callee   : `sub_1C7CE8`, at 0x001C7CE8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"

typedef struct {
    char gap[4]; Entry *node; char pad[12]; Phase phase;
    char data[16]; Vec point; char pad2[16]; float *times; float count; unsigned index;
} Action;
extern float sub_12B60(Entry *);
extern void *sub_164E70(Action *) __attribute__((visibility("hidden")));
extern void sub_1C7CE8(void *, unsigned, Vec *);

void sub_165270(Action *a)
{
    switch (a->phase.index) {
    case 2: {
        if (!(a->index < a->count))
            break;
        float t = sub_12B60(a->node);
        if (a->times[a->index] < t) {
            unsigned index = a->index;
            void *part = sub_164E70(a);
            a->index = index + 1;
            sub_1C7CE8(part, index, &a->point);
        }
    }
    }
}
