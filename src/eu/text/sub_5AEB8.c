/*
 * Target   : EU (BCES00052)
 * Address  : 0x0005AEB8 (disc)
 * Extent   : 0x0005AEB8 .. 0x0005AF3C (132 bytes, 33 instructions)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Callee   : `sub_5AD08`, at 0x0005AD08 (disc)
 * Callee   : `sub_5AD98`, at 0x0005AD98 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A41C, 0x0088A430 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
struct State { int mode; float time; unsigned char first; };
struct S { char pad[20]; struct State state; char gap[8]; float x,y; unsigned char flag; };
struct Data { char pad[4]; float x; };
struct Clock { char pad[180]; float time; };
extern struct Clock g_10731D00[];
extern __attribute__((visibility("hidden"))) struct Data *sub_5AD08(struct S *);
extern __attribute__((visibility("hidden"))) void sub_5AD98(struct S *);

void sub_5AEB8(struct S *s)
{
    struct Data *d = sub_5AD08(s);
    s->y = 5.f;
    s->x = d->x;
    s->flag = 1;
    sub_5AD98(s);
    struct State *state = &s->state;
    state->mode = 0;
    state->first = 1;
    state->time = g_10731D00->time;
}
