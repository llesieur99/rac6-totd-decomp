/*
 * Target   : EU (BCES00052)
 * Address  : 0x0018C1E8 (disc)
 * Extent   : 0x0018C1E8 .. 0x0018C268 (128 bytes, 32 instructions)
 * Callee   : `sub_C0228`, at 0x000C0228 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

struct Actor { char pad[2032]; int state; };
extern int sub_C0228(struct Actor *, unsigned);
int sub_18C1E8(struct Actor *a, unsigned id)
{
    switch (id) {
    case 5: return a->state ? 1392 : 661;
    case 8: return 1391;
    default: return sub_C0228(a,id);
    }
}
