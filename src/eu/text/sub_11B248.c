/*
 * Target   : EU (BCES00052)
 * Address  : 0x0011B248 (disc)
 * Extent   : 0x0011B248 .. 0x0011B264 (28 bytes, 7 instructions)
 * Callee   : `sub_11AA58`, at 0x0011AA58 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct {char pad[160];unsigned index;} Action;
extern void sub_11AA58(Action*) __attribute__((visibility("hidden")));
void sub_11B248(Action *a)
{
    if (a->index - 1 <= 3)
        sub_11AA58(a);
}
