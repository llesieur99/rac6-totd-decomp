/*
 * Target   : EU (BCES00052)
 * Address  : 0x00157358 (disc)
 * Extent   : 0x00157358 .. 0x00157418 (192 bytes, 48 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_1570B0`, at 0x001570B0 (disc)
 * Callee   : `sub_157150`, at 0x00157150 (disc)
 * Callee   : `sub_157040`, at 0x00157040 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

#define LOCAL __attribute__((visibility("hidden")))

typedef unsigned long long Handle;
typedef struct { char pad[600]; Handle target; } Unit;
typedef struct {
    char pad[16];
    Unit *unit;
    int state;
} Actor;

extern unsigned char sub_11190(Handle *);
extern LOCAL _Bool sub_1570B0(unsigned long long);
extern LOCAL _Bool sub_157150(unsigned long long);
extern LOCAL _Bool sub_157040(unsigned long long);

static inline int moving(Handle *h)
{
    return h && sub_11190(h);
}

int sub_157358(Actor *a)
{
    if (a->state != 1 && moving(&a->unit->target))
        return sub_1570B0((unsigned)a) || sub_157150((unsigned)a)
            || sub_157040((unsigned)a);
    return 0;
}
