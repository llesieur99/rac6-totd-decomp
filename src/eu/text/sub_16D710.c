/*
 * Target   : EU (BCES00052)
 * Address  : 0x0016D710 (disc)
 * Extent   : 0x0016D710 .. 0x0016D7E0 (208 bytes, 52 instructions)
 * Includes the section alignment nop at 0x16D7DC.
 * Callee   : `sub_16D398`, at 0x0016D398 (disc)
 * Callee   : `sub_D2080`, at 0x000D2080 (disc)
 * Callee   : `sub_D2518`, at 0x000D2518 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */


typedef struct { float v[4]; } __attribute__((aligned(16))) Vec;
typedef struct { char pad[1360]; void *object; } Unit;

typedef struct {
    char pad[4]; Vec *frame; char gap[8];
    Unit *unit;
    unsigned mode; char gap18[24];
    Vec target;
    float f40, value;
} Action;
extern void sub_D2080(void *);
extern void sub_D2518(void *, Vec *, float, float, Vec);

static inline void update(void *obj, Vec *target, float value, float t, Vec position)
{
    if (obj)
        sub_D2518(obj, target, value, t, position);
}

extern void sub_16D398(Action *) __attribute__((visibility("hidden")));
void sub_16D710(Action *a)
{
    sub_16D398(a);
    switch (a->mode) {
    case 0:
    case 3:
        if (a->unit->object)
            sub_D2080(a->unit->object);
        break;
    case 1:
    case 2:
        update(a->unit->object, &a->target, a->f40, a->value, a->frame[2]);
        break;
    }
}
