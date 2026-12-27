/*
 * Target   : EU (BCES00052)
 * Address  : 0x0015EB98 (disc)
 * Extent   : 0x0015EB98 .. 0x0015EBC8 (48 bytes, 12 instructions)
 * Callee   : `sub_15D420`, at 0x0015D420 (disc)
 * Callee   : `sub_15E308`, at 0x0015E308 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#define LOCAL __attribute__((visibility("hidden")))

extern void sub_15D420(void *) LOCAL;
extern void sub_15E308(void *) LOCAL;

void sub_15EB98(void *self)
{
    sub_15D420(self);
    sub_15E308(self);
}
