/*
 * Target   : EU (BCES00052)
 * Address  : 0x0011FA58 (disc)
 * Extent   : 0x0011FA58 .. 0x0011FA9C (68 bytes, 17 instructions)
 * Callee   : `sub_11F730`, at 0x0011F730 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */

typedef struct {
    char pad0[61];
    unsigned char active;
} Object;

__attribute__((visibility("hidden"))) extern void sub_11F730(unsigned long long);

void sub_11FA58(Object *o)
{
    if (o->active) {
        sub_11F730((unsigned int)o);
        o->active = 0;
    }
}
