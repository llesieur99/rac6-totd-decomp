/*
 * Target   : EU (BCES00052)
 * Address  : 0x00143358 (disc)
 * Extent   : 0x00143358 .. 0x00143418 (192 bytes, 48 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_142A10`, at 0x00142A10 (disc)
 * Callee   : `sub_1B9750`, at 0x001B9750 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "actor.h"

typedef struct {
    char gap[4]; Entry *node; char pad[12]; Phase phase;
    char data[16]; Vec point; char pad2[16]; float *times; float count; unsigned index;
} Action;
extern float sub_12B60(Entry *);
extern void *sub_142A10(Action *) __attribute__((visibility("hidden")));
extern void sub_1B9750(void *, Vec);

void sub_143358(Action *a)
{
    switch (a->phase.index) {
    case 2: {
        if (!(a->index < a->count))
            break;
        float t = sub_12B60(a->node);
        if (a->times[a->index] < t) {
            void *part = sub_142A10(a);
            sub_1B9750(part, a->point);
            ++a->index;
        }
    }
    }
}
