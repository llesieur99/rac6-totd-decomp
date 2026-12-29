/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Five functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_116FC8`: a leaf routine and one branch.
 * * `sub_116FF0`: a leaf routine.
 * * `sub_116FF8`: a routine of two calls.
 * * `sub_117418`: a routine of four calls and three branches.
 * * `sub_1174D0`: a routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_116FC8`
 * Address  : 0x00116FC8
 * Extent   : 0x00116FC8 .. 0x00116FF0 (40 bytes, 10 instructions)
 * Symbol   : `sub_116FF0`
 * Address  : 0x00116FF0
 * Extent   : 0x00116FF0 .. 0x00116FF8 (8 bytes, 2 instructions)
 * Symbol   : `sub_117418`
 * Address  : 0x00117418
 * Extent   : 0x00117418 .. 0x001174D0 (184 bytes, 46 instructions)
 * Symbol   : `sub_1174D0`
 * Address  : 0x001174D0
 * Extent   : 0x001174D0 .. 0x001174F8 (40 bytes, 10 instructions)
 * Symbol   : `sub_116FF8`
 * Address  : 0x00116FF8 (disc)
 * Extent   : 0x00116FF8 .. 0x001170FC (260 bytes, 65 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_195770`, at 0x00195770 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008917F0, 0x008917F4, 0x008917F8, 0x008917FC, 0x00891800,
 *            0x00891814, 0x00891818 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_116FC8.cpp
 *
 * The source of `sub_116FF8` is by cadelass, who wrote it from the
 * European build, BCES00052 v01.00, and matched it there.  Here it has the
 * disc's addresses, and callers and callees stand in one file.  The names,
 * the types and the layouts are inferences; a type or a global that two
 * functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

extern "C" void *sub_116FC8(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0x68;

    if (*(const int *)(entry + 0x8) == 759)
        return *(void *const *)entry;
    return 0;
}

struct sub_117418_s0;

struct sub_117418_s1;

struct sub_117418_s2;

extern "C" unsigned int sub_116FF0(const char *object)
{
    return *(const unsigned int *)(object + 0x10);
}

struct sub_117418_s0 {
    char pad_0[0x88];
    char *f_88;
};

struct sub_117418_s1 {
    struct sub_117418_s0 *f_0;
};

struct sub_117418_s2 {
    char pad_0[0x4];
    unsigned int f_4;
    char pad_8[0x8];
    struct sub_117418_s1 *f_10;
    unsigned int f_14;
    char pad_18[0x14];
    float f_2c;
    float f_30;
};

extern "C" float sub_12B60(unsigned int);

extern "C" void sub_195770(unsigned int, float, float);

extern "C" void sub_117418(struct sub_117418_s2 *p0)
{
    unsigned int r0 = sub_116FF0((char *)p0);
    sub_195770(r0, 25.0f, 0.5f);
    if (p0->f_14 == 0) {
        float r2 = sub_12B60(p0->f_4);
        if (p0->f_2c <= r2 && p0->f_30 >= r2) {
            struct sub_117418_s1 *v0 = p0->f_10;
            struct sub_117418_s0 *v1 = v0->f_0;
            char *v2 = v1->f_88;
            ((void (*)(void *))v2)(v0);
        }
    }
}

extern "C" void sub_1174D0(const char *p0)
{
    char *r0 = (char *)(sub_116FF0(p0));
    *(unsigned char *)(r0 + 0x8AC) = 0;
}

typedef struct { unsigned state; float start; unsigned char changed; } Timer;

extern struct { char pad[180]; float time; } g_10731D00;

typedef struct { unsigned id; float a,b,c,d; unsigned index; float duration; } Params;

typedef struct { char pad[2220]; unsigned char value; } Part;

typedef struct { char pad[1360]; Part *part; } Unit;

typedef struct { char pad[16]; Unit *unit; Timer timer; unsigned id; float a,b,c,d; unsigned index; float duration; } Actor;

extern unsigned g_106755B0;

extern "C" void sub_116FF8(Actor *a)
{
    Params *p=((Params *)sub_116FC8((const char *)a));
    a->id=p->id;
    a->a=p->a;
    a->b=p->b;
    a->c=p->c;
    a->d=p->d;
    a->index=p->index;
    a->duration=p->duration;
    float duration=a->duration;
    unsigned next=g_106755B0*214013u+2531011u;
    g_106755B0=next>>1;
    float low=duration*-0.1f;
    a->duration=duration+(low+((next>>8)*0x1p-24f)*(duration*0.1f-low));
    ((Part *)sub_116FF0((const char *)a))->value=1;
    Timer *t=&a->timer;
    t->state=0;
    t->changed=1;
    t->start=g_10731D00.time;
}
