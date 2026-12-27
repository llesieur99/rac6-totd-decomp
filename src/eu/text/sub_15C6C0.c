/*
 * Target   : EU (BCES00052)
 * Address  : 0x0015C6C0 (disc)
 * Extent   : 0x0015C6C0 .. 0x0015C7C0 (256 bytes, 64 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_15C3D0`, at 0x0015C3D0 (disc)
 * Callee   : `sub_15C440`, at 0x0015C440 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct {
    char pad_0[0x258];
    int handle;
} Target;

typedef struct {
    char pad_0[0x10];
    Target *unit;
    char pad_14[4];
    int handle;
    char pad_1c[0xC];
    int state;
} Owner;

extern unsigned char sub_11190(int *);
extern unsigned char sub_15C3D0(Owner *) __attribute__((visibility("hidden")));
extern unsigned char sub_15C440(Owner *) __attribute__((visibility("hidden")));

static inline _Bool busy(Owner *o)
{
    int *h = &o->unit->handle;
    return h && sub_11190(h);
}

int sub_15C6C0(Owner *o)
{
    if (!sub_11190(&o->handle) && sub_15C3D0(o))
        return 1;
    if (o->state != 2)
        return 0;
    if (!busy(o) && sub_15C3D0(o))
        return 1;
    return sub_15C440(o);
}
