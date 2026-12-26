/*
 * Target   : EU (BCES00052)
 * Address  : 0x001455C0 (disc)
 * Extent   : 0x001455C0 .. 0x001455DC (28 bytes, 7 instructions)
 * Callee   : `sub_144CE8`, at 0x00144CE8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct {char pad[20];unsigned index;} Action;
extern void sub_144CE8(Action*) __attribute__((visibility("hidden")));
void sub_1455C0(Action *a)
{
    if (a->index - 1 <= 2)
        sub_144CE8(a);
}
