/*
 * Target   : EU (BCES00052)
 * Address  : 0x00158D40 (disc)
 * Extent   : 0x00158D40 .. 0x00158DF0 (176 bytes, 44 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_158728`, at 0x00158728 (disc)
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
extern void sub_158728(Action *, unsigned, Vec *) __attribute__((visibility("hidden")));

void sub_158D40(Action *a)
{
    if (a->state == 1 && (float)a->index < a->limit) {
        float t = sub_12B60(a->node);
        if (a->times[a->index] < t) {
            sub_158728(a, a->index++, &a->point);
        }
    }
}
