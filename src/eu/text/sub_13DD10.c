/*
 * Target   : EU (BCES00052)
 * Address  : 0x0013DD10 (disc)
 * Extent   : 0x0013DD10 .. 0x0013DDE0 (208 bytes, 52 instructions)
 * Callee   : `sub_13D868`, at 0x000013D868 (disc)
 * Callee   : `sub_13CFA0`, at 0x000013CFA0 (disc)
 * Callee   : `sub_13D0D8`, at 0x000013D0D8 (disc)
 * Callee   : `sub_13CDC0`, at 0x000013CDC0 (disc)
 * Callee   : `sub_13CEE8`, at 0x000013CEE8 (disc)
 * Callee   : `sub_13D230`, at 0x000013D230 (disc)
 * Callee   : `sub_D10F0`, at 0x000D10F0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0089231C (disc)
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
extern void sub_13D868(unsigned long long);
extern void sub_13CFA0(unsigned long long) __attribute__((visibility("hidden")));
extern void sub_13D0D8(unsigned long long) __attribute__((visibility("hidden")));
extern void sub_13CDC0(unsigned long long) __attribute__((visibility("hidden")));
extern void sub_13CEE8(unsigned long long) __attribute__((visibility("hidden")));
extern void sub_13D230(unsigned long long) __attribute__((visibility("hidden")));

void sub_13DD10(State *s)
{
    switch (s->f70) {
    case 1:
        sub_13D230((unsigned int)s);
        break;
    case 0:
        sub_13CFA0((unsigned int)s);
        break;
    case 5:
        sub_13D0D8((unsigned int)s);
        break;
    case 4:
        sub_13CDC0((unsigned int)s);
        break;
    case 3:
        sub_13CEE8((unsigned int)s);
        break;
    case 2:
        sub_13D868((unsigned int)s);
        break;
    }
    if (s->f80)
        sub_D10F0(s->f20);
}
