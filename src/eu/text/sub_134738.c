/*
 * Target   : EU (BCES00052)
 * Address  : 0x00134738 (disc)
 * Extent   : 0x00134738 .. 0x001347F8 (192 bytes, 48 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_1340E0`, at 0x001340E0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { char pad_0[0x6e]; unsigned char active; } Body;

typedef struct {
    char pad_0[4];
    Body *node;
    char pad_8[0xc];
    int state;
    char pad_18[0x18];
    Vec point;
    float *times;
    float limit;
    unsigned int index;
} Action;

extern float sub_12B60(Body *);
extern void sub_1340E0(Action *, Vec *) __attribute__((visibility("hidden")));

void sub_134738(Action *a)
{
    if (a->state == 1 && (float)a->index < a->limit) {
        float t = sub_12B60(a->node);
        if (a->times[a->index] < t) {
            a->index++;
            if (a->node->active)
                sub_1340E0(a, &a->point);
        }
    }
}
