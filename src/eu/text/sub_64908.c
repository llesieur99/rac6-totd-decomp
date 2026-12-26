/*
 * Target   : EU (BCES00052)
 * Address  : 0x00064908 (disc)
 * Extent   : 0x00064908 .. 0x000649F4 (236 bytes, 59 instructions)
 * Callee   : `sub_11690`, at 0x00011690 (disc)
 * Callee   : `sub_BBAB8`, at 0x000BBAB8 (disc)
 * Callee   : `sub_BBB48`, at 0x000BBB48 (disc)
 * Callee   : `sub_BB9A8`, at 0x000BB9A8 (disc)
 * Callee   : `sub_B9DC8`, at 0x000B9DC8 (disc)
 * Callee   : `sub_11960`, at 0x00011960 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A7EC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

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
    char pad_0[0x14];
    Entry *moby;
    char pad_18[0x128];
    float f_140;
    float f_144;
} Actor;

extern void sub_11690(Query *, int, int, int);
extern void sub_BBAB8(Reaction *);
extern void sub_BBB48(Reaction *, Entry *, int);
extern void sub_BB9A8(Reaction *, float, int, int, int, float);
extern void sub_B9DC8(char *, float, Query *, Reaction *);
extern void sub_11960(unsigned long long);

void sub_64908(Actor *self)
{
    Query q;
    Reaction r;
    Entry *m;
    sub_11690(&q, 7, 0, 0);
    m = self->moby;
    q.group = m->group;
    q.moby = (unsigned int)m;
    sub_BBAB8(&r);
    sub_BBB48(&r, self->moby, 1);
    sub_BB9A8(&r, self->f_140, 0x8000, 0, 4, 0.0f);
    sub_B9DC8(self->moby->pos, self->f_144, &q, &r);
    sub_11960((unsigned long long)&q);
}
