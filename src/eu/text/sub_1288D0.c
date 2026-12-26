/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_1288D0`
 * Address  : 0x001288D0 (disc)
 * Extent   : 0x001288D0 .. 0x00128924 (84 bytes, 21 instructions)
 * Callee   : `sub_128818`, at 0x00128818 (disc)
 * Callee   : `sub_C2660`, at 0x000C2660 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 */
typedef struct { char pad[16]; void *unit; } Action;
extern int sub_128818(Action *) __attribute__((visibility("hidden")));
extern unsigned char sub_C2660(void *);
int sub_1288D0(Action *a)
{
    if ((unsigned char)sub_128818(a))
        return 1;
    return sub_C2660(a->unit);
}
