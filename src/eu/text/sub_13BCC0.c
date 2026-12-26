/*
 * Target   : EU (BCES00052)
 * Address  : 0x0013BCC0 (disc)
 * Extent   : 0x0013BCC0 .. 0x0013BD90 (208 bytes, 52 instructions)
 * Callee   : `sub_13B818`, at 0x000013B818 (disc)
 * Callee   : `sub_13B0A8`, at 0x000013B0A8 (disc)
 * Callee   : `sub_13AC48`, at 0x000013AC48 (disc)
 * Callee   : `sub_13AEC8`, at 0x000013AEC8 (disc)
 * Callee   : `sub_13AFF0`, at 0x000013AFF0 (disc)
 * Callee   : `sub_13B1E0`, at 0x000013B1E0 (disc)
 * Callee   : `sub_D10F0`, at 0x000D10F0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0089227C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct {
    char pad_0[0x20];
    char f20[0x50];
    unsigned int f70;
    char pad_74[0xC];
    unsigned char f80;
} State;

extern void sub_D10F0(void *);
extern void sub_13B818(unsigned long long);
extern void sub_13B0A8(unsigned long long) __attribute__((visibility("hidden")));
extern void sub_13AC48(unsigned long long) __attribute__((visibility("hidden")));
extern void sub_13AEC8(unsigned long long) __attribute__((visibility("hidden")));
extern void sub_13AFF0(unsigned long long) __attribute__((visibility("hidden")));
extern void sub_13B1E0(unsigned long long) __attribute__((visibility("hidden")));

void sub_13BCC0(State *s)
{
    switch (s->f70) {
    case 1:
        sub_13B1E0((unsigned int)s);
        break;
    case 0:
        sub_13B0A8((unsigned int)s);
        break;
    case 5:
        sub_13AC48((unsigned int)s);
        break;
    case 4:
        sub_13AEC8((unsigned int)s);
        break;
    case 3:
        sub_13AFF0((unsigned int)s);
        break;
    case 2:
        sub_13B818((unsigned int)s);
        break;
    }
    if (s->f80)
        sub_D10F0(s->f20);
}
