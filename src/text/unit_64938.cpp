/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_64938`: a routine of six calls.
 * * `sub_64A28`: a routine of four calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_64938`
 * Address  : 0x00064938 (disc)
 * Extent   : 0x00064938 .. 0x00064A24 (236 bytes, 59 instructions)
 * Symbol   : `sub_64A28`
 * Address  : 0x00064A28 (disc)
 * Extent   : 0x00064A28 .. 0x00064AC8 (160 bytes, 40 instructions)
 * Callee   : `sub_11690`, at 0x00011690 (disc)
 * Callee   : `sub_BBAE8`, at 0x000BBAE8 (disc)
 * Callee   : `sub_BBB78`, at 0x000BBB78 (disc)
 * Callee   : `sub_BB9D8`, at 0x000BB9D8 (disc)
 * Callee   : `sub_B9DF8`, at 0x000B9DF8 (disc)
 * Callee   : `sub_11960`, at 0x00011960 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A7EC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_64938.cpp
 *
 * The source of `sub_64938` and `sub_64A28` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file.
 * The names, the types and the layouts are inferences; a type or a global
 * that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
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

extern "C" void sub_11690(Query *, int, int, int);

extern "C" void sub_BBAE8(Reaction *);

extern "C" void sub_BBB78(Reaction *, Entry *, int);

extern "C" void sub_BB9D8(Reaction *, float, int, int, int, float);

extern "C" void sub_B9DF8(char *, float, Query *, Reaction *);

extern "C" void sub_11960(unsigned long long);

extern "C" void sub_64938(Actor *self)
{
    Query q;
    Reaction r;
    Entry *m;
    sub_11690(&q, 7, 0, 0);
    m = self->moby;
    q.group = m->group;
    q.moby = (unsigned int)m;
    sub_BBAE8(&r);
    sub_BBB78(&r, self->moby, 1);
    sub_BB9D8(&r, self->f_140, 0x8000, 0, 4, 0.0f);
    sub_B9DF8(self->moby->pos, self->f_144, &q, &r);
    sub_11960((unsigned long long)&q);
}

typedef struct Entry_64A28 Entry_64A28;

typedef struct {
    Entry_64A28 *moby;
    char pad_4[0x60];
    int f_64;
    char pad_68[24];
} __attribute__((aligned(16))) Effect;

typedef struct {
    unsigned int value;
} EffectKey;

typedef struct Actor_64A28 Actor_64A28;

typedef void (*Action)(Actor_64A28 *);

struct Actor_64A28 {
    char *vtable;
    char pad_4[0x10];
    Entry_64A28 *moby;
};

extern "C" void sub_137E0(Effect *, int);

extern "C" void sub_11070(EffectKey *, Effect *);

extern "C" void sub_64A28(Actor_64A28 *self)
{
    EffectKey res;
    Effect req;
    sub_137E0(&req, 49);
    req.moby = self->moby;
    req.f_64 = 1;
    sub_11070(&res, &req);
    sub_64938((Actor *)self);
    (*(Action *)(self->vtable + 0x18))(self);
}
