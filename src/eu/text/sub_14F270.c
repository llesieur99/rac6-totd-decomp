/*
 * Target   : EU (BCES00052)
 * Address  : 0x0014F270 (disc)
 * Extent   : 0x0014F270 .. 0x0014F28C (28 bytes, 7 instructions)
 * Callee   : `sub_14E7C0`, at 0x0014E7C0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct {char pad[160];unsigned index;} Action;
extern void sub_14E7C0(Action*) __attribute__((visibility("hidden")));
void sub_14F270(Action *a)
{
    if (a->index - 1 <= 3)
        sub_14E7C0(a);
}
