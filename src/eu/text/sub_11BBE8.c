/*
 * Target   : EU (BCES00052)
 * Address  : 0x0011BBE8 (disc)
 * Extent   : 0x0011BBE8 .. 0x0011BC0C (36 bytes, 9 instructions)
 * Callee   : `sub_11BA20`, at 0x0011BA20 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct Action Action;
extern int sub_11BA20(Action *) __attribute__((visibility("hidden")));

unsigned char sub_11BBE8(Action *a)
{
    return sub_11BA20(a);
}
