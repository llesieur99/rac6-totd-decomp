/*
 * Target   : EU (BCES00052)
 * Address  : 0x00188F98 (disc)
 * Extent   : 0x00188F98 .. 0x00189028 (144 bytes, 36 instructions)
 * Callee   : `sub_187108`, at 0x00187108 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

struct Actor { char pad[2032]; int state; };
extern int sub_187108(struct Actor *, unsigned);
int sub_188F98(struct Actor *a, unsigned id)
{
    switch (id) {
    case 5: return a->state ? 1392 : 661;
    case 8: return 1391;
    case 21: return 1742;
    default: return sub_187108(a,id);
    }
}
