/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_190A60`
 * Address  : 0x00190A60 (disc)
 * Extent   : 0x00190A60 .. 0x00190A94 (52 bytes, 13 instructions)
 * Callee   : `sub_C1128`, at 0x000C1128 (disc)
 * Callee   : `sub_190838`, at 0x00190838 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */

struct Actor;
extern "C" {
void sub_C1128(Actor *);
void sub_190838(Actor *) __attribute__((visibility("hidden")));
}
extern "C"
void sub_190A60(Actor *p)
{
    sub_C1128(p);
    sub_190838(p);
}
