/*
 * Target   : EU (BCES00052)
 * Address  : 0x00016020 (disc)
 * Extent   : 0x00016020 .. 0x00016128 (264 bytes, 66 instructions)
 * Global   : `g_10723AD4`, at 0x10723AD4 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00887FD4, 0x00887FD8, 0x00887FDC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#include "../text/records_16020_0001.h"
#include "FPU.h"

typedef struct {
    unsigned pad;
    unsigned short *indices;
    unsigned short pad8, count;
    unsigned rest;
} List;
extern List *g_10723AD4;
extern Point *g_10723AC0;

static inline float distance(const Vec *a, const Vec *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;
    return ppu_sqrt(x * x + y * y + z * z);
}

static inline _Bool closer(float a, float b)
{
    return a < b;
}

int sub_16020(Cursor *self, const Vec *position, unsigned char allowCurrent)
{
    List *list = self->group == -1 ? 0 : &g_10723AD4[self->group];
    int best = -1;
    float limit = 0x1p64f;
    if (list) {
        int i;
        for (i = 0; i < list->count; ++i) {
            int index = list->indices[i];
            if (index == self->current && !allowCurrent)
                continue;
            Point *point = index == -1 ? 0 : &g_10723AC0[index];
            float d = distance(position, &point->position);
            if (closer(d, limit)) {
                limit = d;
                best = index;
            }
        }
    }
    return best;
}
