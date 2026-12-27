/*
 * Target   : EU (BCES00052)
 * Address  : 0x0017CD30 (disc)
 * Extent   : 0x0017CD30 .. 0x0017CE58 (296 bytes, 74 instructions)
 * Callee   : `sub_C0EA8`, at 0x000C0EA8 (disc)
 * Callee   : `sub_179828`, at 0x00179828 (disc)
 * Callee   : `sub_1798A0`, at 0x001798A0 (disc)
 * Callee   : `sub_17B158`, at 0x0017B158 (disc)
 * Callee   : `sub_17A290`, at 0x0017A290 (disc)
 * Callee   : `sub_10550`, at 0x00010550 (disc)
 * Callee   : `sub_113F0`, at 0x000113F0 (disc)
 * Callee   : `sub_17A498`, at 0x0017A498 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0089312C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef struct {
    char pad_0[0x54];
    char link[0xd0];
    float f_124;
    char pad_128[0x48c];
    int f_5b4;
} Actor;

extern void sub_C0EA8(Actor *);
extern void sub_179828(Actor *) __attribute__((visibility("hidden")));
extern void sub_1798A0(Actor *) __attribute__((visibility("hidden")));
extern void sub_17B158(Actor *) __attribute__((visibility("hidden")));
extern void sub_17A290(Actor *) __attribute__((visibility("hidden")));
extern void sub_17A498(Actor *) __attribute__((visibility("hidden")));
extern void *sub_10550(void *);
extern int sub_113F0(void *);

#define PLAYING(a, id) (sub_113F0(sub_10550((a)->link)) == (id))

void sub_17CD30(Actor *a)
{
    sub_C0EA8(a);
    if (a->f_124 > 0.0f) {
        sub_179828(a);
        sub_1798A0(a);
        sub_17B158(a);
    }
    if (a->f_5b4 == 0)
        sub_17A290(a);
    if (PLAYING(a, 516) || PLAYING(a, 1026) || PLAYING(a, 786) || PLAYING(a, 1738))
        return;
    sub_17A498(a);
}
