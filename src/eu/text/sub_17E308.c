/*
 * Target   : EU (BCES00052)
 * Address  : 0x0017E308 (disc)
 * Extent   : 0x0017E308 .. 0x0017E374 (108 bytes, 27 instructions)
 * Callee   : `sub_CDC88`, at 0x000CDC88 (disc)
 * Callee   : `sub_C0EA8`, at 0x000C0EA8 (disc)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Callee   : `sub_17DEA0`, at 0x0017DEA0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef struct {
    char pad_0[0x14];
    void *entry;
    char pad_18[0x5a8];
    char grip[0xd8];
    unsigned char gripping;
} Actor;

extern void sub_CDC88(char *);
extern void sub_C0EA8(Actor *);
extern void sub_13960(void *);
extern void sub_17DEA0(Actor *) __attribute__((visibility("hidden")));

void sub_17E308(Actor *a)
{
    if (a->gripping)
        sub_CDC88(a->grip);
    sub_C0EA8(a);
    sub_13960(a->entry);
    sub_17DEA0(a);
}
