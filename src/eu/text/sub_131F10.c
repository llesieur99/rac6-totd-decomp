/*
 * Target   : EU (BCES00052)
 * Address  : 0x00131F10 (disc)
 * Extent   : 0x00131F10 .. 0x00131F90 (128 bytes, 32 instructions)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_131308`, at 0x00131308 (disc)
 * Callee   : `sub_CC9E0`, at 0x000CC9E0 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891FA0, 0x00891FD8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef struct {
    char pad_0[0x18];
    char control[0x48];
    int state;
    char pad_64[4];
    float timer;
} Action;

extern char g_10731DA0[];
extern unsigned char sub_14000(void *, float *, float);
extern void sub_131308(Action *) __attribute__((visibility("hidden")));
extern void sub_CC9E0(void *);

void sub_131F10(Action *a)
{
    sub_14000(g_10731DA0, &a->timer, 1.0f);
    sub_131308(a);
    if (a->state == 2)
        sub_CC9E0(a->control);
}
