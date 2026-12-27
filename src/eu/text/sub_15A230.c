/*
 * Target   : EU (BCES00052)
 * Address  : 0x0015A230 (disc)
 * Extent   : 0x0015A230 .. 0x0015A248 (24 bytes, 6 instructions)
 * Callee   : `sub_159CA0`, at 0x00159CA0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct {
    char pad_0[0x40];
    unsigned int state;
} Owner;

extern void sub_159CA0(Owner *) __attribute__((visibility("hidden")));

void sub_15A230(Owner *o)
{
    if (o->state <= 1)
        sub_159CA0(o);
}
