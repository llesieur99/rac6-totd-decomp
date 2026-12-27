/*
 * Target   : EU (BCES00052)
 * Address  : 0x0016FB08 (disc)
 * Extent   : 0x0016FB08 .. 0x0016FB98 (144 bytes, 36 instructions)
 * Callee   : `sub_16F650`, at 0x0016F650 (disc)
 * Callee   : `sub_16F5B0`, at 0x0016F5B0 (disc)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct { char gap[20]; void *node; } Owner;
typedef struct { char gap[16]; Owner *owner; } Action;
extern void sub_16F650(Action *) __attribute__((visibility("hidden")));
extern void sub_16F5B0(Action *) __attribute__((visibility("hidden")));
extern int sub_10DC0(void *);
extern unsigned char sub_11330(void *);
void sub_16FB08(Action *s)
{
    sub_16F650(s);
    if (sub_10DC0(s->owner->node)==3 && !sub_11330(s->owner->node))
        sub_16F5B0(s);
}
