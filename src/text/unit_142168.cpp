/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Five functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_142168`: a leaf routine and one branch.
 * * `sub_142190`: a leaf routine.
 * * `sub_142198`: a routine of two calls.
 * * `sub_142638`: a routine of four calls and three branches.
 * * `sub_1426E0`: a routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_142168`
 * Address  : 0x00142168
 * Extent   : 0x00142168 .. 0x00142190 (40 bytes, 10 instructions)
 * Symbol   : `sub_142190`
 * Address  : 0x00142190
 * Extent   : 0x00142190 .. 0x00142198 (8 bytes, 2 instructions)
 * Symbol   : `sub_142638`
 * Address  : 0x00142638
 * Extent   : 0x00142638 .. 0x001426E0 (168 bytes, 42 instructions)
 * Symbol   : `sub_1426E0`
 * Address  : 0x001426E0
 * Extent   : 0x001426E0 .. 0x00142708 (40 bytes, 10 instructions)
 * Symbol   : `sub_142198`
 * Address  : 0x00142198 (disc)
 * Extent   : 0x00142198 .. 0x0014229C (260 bytes, 65 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_1B4720`, at 0x001B4720 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892454, 0x00892458, 0x0089245C, 0x00892460, 0x00892464,
 *            0x00892478, 0x0089247C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_142168.cpp
 *
 * The source of `sub_142198` is by cadelass, who wrote it from the
 * European build, BCES00052 v01.00, and matched it there.  Here it has the
 * disc's addresses, and callers and callees stand in one file.  The names,
 * the types and the layouts are inferences; a type or a global that two
 * functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

extern "C" void *sub_142168(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0x68;

    if (*(const int *)(entry + 0x8) == 759)
        return *(void *const *)entry;
    return 0;
}

struct sub_142638_s0;

struct sub_142638_s1;

struct sub_142638_s2;

extern "C" unsigned int sub_142190(const char *object)
{
    return *(const unsigned int *)(object + 0x10);
}

struct sub_142638_s0 {
    char pad_0[0x88];
    char *f_88;
};

struct sub_142638_s1 {
    struct sub_142638_s0 *f_0;
};

struct sub_142638_s2 {
    char pad_0[0x4];
    unsigned int f_4;
    char pad_8[0x8];
    struct sub_142638_s1 *f_10;
    unsigned int f_14;
    char pad_18[0x14];
    float f_2c;
    float f_30;
};

extern "C" float sub_12B60(unsigned int);

extern "C" void sub_1B4720(unsigned int, float, float);

extern "C" void sub_142638(struct sub_142638_s2 *p0)
{
    unsigned int r0 = sub_142190((char *)p0);
    sub_1B4720(r0, 25.0f, 0.5f);
    if (p0->f_14 == 1) {
        float r2 = sub_12B60(p0->f_4);
        if (p0->f_2c <= r2 && p0->f_30 >= r2) {
            struct sub_142638_s1 *v0 = p0->f_10;
            struct sub_142638_s0 *v1 = v0->f_0;
            char *v2 = v1->f_88;
            ((void (*)(void *))v2)(v0);
        }
    }
}

extern "C" void sub_1426E0(const char *p0)
{
    char *r0 = (char *)(sub_142190(p0));
    *(unsigned char *)(r0 + 0x6EC) = 0;
}

typedef struct { unsigned state; float start; unsigned char changed; } Timer;

extern struct { char pad[180]; float time; } g_10731D00;

typedef struct { unsigned id; float a,b,c,d; unsigned index; float duration; } Params;

typedef struct { char pad[1772]; unsigned char value; } Part;

typedef struct { char pad[1360]; Part *part; } Unit;

typedef struct { char pad[16]; Unit *unit; Timer timer; unsigned id; float a,b,c,d; unsigned index; float duration; } Actor;

extern unsigned g_106755B0;

extern "C" void sub_142198(Actor *a)
{
    Params *p=((Params *)sub_142168((const char *)a));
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
    ((Part *)sub_142190((const char *)a))->value=1;
    Timer *t=&a->timer;
    t->state=0;
    t->changed=1;
    t->start=g_10731D00.time;
}
