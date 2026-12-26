/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_10C710`
 * Address  : 0x0010C710 (disc)
 * Extent   : 0x0010C710 .. 0x0010C788 (120 bytes, 30 instructions)
 * Callee   : `sub_D09F8`, at 0x000D09F8 (disc)
 * Callee   : `sub_10BE90`, at 0x0010BE90 (disc)
 * Callee   : `sub_10C2F8`, at 0x0010C2F8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 */
extern void sub_10BE90(void *) __attribute__((visibility("hidden")));
extern void sub_D09F8(void *);
extern void sub_10C2F8(void *) __attribute__((visibility("hidden")));

typedef struct { char pad[168]; int state; } Action;

void sub_10C710(Action *a)
{
    sub_10BE90(a);
    sub_D09F8((char *)a + 32);
    if (a->state == 1)
        sub_10C2F8(a);
}
