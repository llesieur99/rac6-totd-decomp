/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: one calls the other as a routine of
 * its own file, and the compiler makes the call so only when it has both.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1D94B8`
 * Address  : 0x001D94B8 (disc)
 * Extent   : 0x001D94B8 .. 0x001D95C0 (264 bytes, 66 instructions)
 * Symbol   : `sub_1D98D8`
 * Address  : 0x001D98D8 (disc)
 * Extent   : 0x001D98D8 .. 0x001D9954 (124 bytes, 31 instructions)
 * Callee   : `sub_11690`, at 0x00011690 (disc)
 * Callee   : `sub_11960`, at 0x00011960 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_B9DF8`, at 0x000B9DF8 (disc)
 * Callee   : `sub_BB9D8`, at 0x000BB9D8 (disc)
 * Callee   : `sub_BBAE8`, at 0x000BBAE8 (disc)
 * Callee   : `sub_BBB78`, at 0x000BBB78 (disc)
 * Global   : `g_101B9EE8`, at 0x101B9EE8 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008951F8, 0x008951FC, 0x00895204, 0x0089521C, 0x00895220 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * The two were matched on the European disc, BCES00052 v01.00, and have
 * the disc's addresses here; the gate has not been run on them on the
 * US disc.
 * The names, the types and the layouts are inferences.
 */

extern "C" {
typedef struct {
    char pad_0[0x30];
    char pos[16];
    char pad_40[0x50];
    unsigned int group;
} Entry;

typedef struct {
    char pad_0[16];
    unsigned int moby;
    unsigned int group;
    char pad_18[16];
} Query;

typedef struct {
    char pad[44];
} Reaction;

typedef struct {
    unsigned int index;
    float start;
    unsigned char fresh;
} Phase;

typedef struct {
    char pad_0[0x14];
    Entry *moby;
    char pad_18[8];
    Phase phase;
    char pad_2c[0xb4 - 0x2c];
    float timer;
} Actor;

typedef struct {
    char pad_0[0xB4];
    float now;
} Clock;

typedef struct {
    char pad[0xEA00];
    float f_ea00;
} Global101B9EE8;

extern Global101B9EE8 g_101B9EE8;
extern Clock g_10731D00[];
extern void sub_11690(Query *, int, int, int);
extern void sub_BBAE8(Reaction *);
extern void sub_BBB78(Reaction *, Entry *, int);
extern void sub_BB9D8(Reaction *, float, int, int, void *, float);
extern void sub_B9DF8(char *, float, Query *, Reaction *);
extern void sub_11960(unsigned long long);

void sub_1D94B8(Actor *self, float f1, void *mask)
{
    Query q;
    Reaction r;
    Entry *m;
    sub_11690(&q, 0, 0, 0);
    m = self->moby;
    q.group = m->group;
    q.moby = (unsigned int)m;
    sub_BBAE8(&r);
    sub_BBB78(&r, self->moby, 1);
    sub_BB9D8(&r, f1, 1, 3, mask, 0.0f);
    sub_B9DF8(self->moby->pos, g_101B9EE8.f_ea00, &q, &r);
    sub_11960((unsigned long long)&q);
}
}

extern "C" {
extern char g_10731DA0[];
extern unsigned char sub_14000(char *, float *, float);

void sub_1D98D8(Actor *self)
{
    float *timer = &self->timer;
    unsigned char done = sub_14000(g_10731DA0, timer, 1.0f);
    Phase *p = &self->phase;
    if (done != 0) {
        p->index = 3;
        p->fresh = 1;
        p->start = g_10731D00->now;
    }
    sub_1D94B8(self, 0.0f, (void *)16);
}
}
