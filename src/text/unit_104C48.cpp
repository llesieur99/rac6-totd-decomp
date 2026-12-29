/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_104C48`: a leaf routine and one branch.
 * * `sub_104C70`: a routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_104C48`
 * Address  : 0x00104C48
 * Extent   : 0x00104C48 .. 0x00104C70 (40 bytes, 10 instructions)
 * Symbol   : `sub_104C70`
 * Address  : 0x00104C70 (disc)
 * Extent   : 0x00104C70 .. 0x00104D68 (248 bytes, 62 instructions)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891228, 0x0089122C, 0x00891230, 0x00891234,
 *            0x00891238 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_104C48.cpp
 *
 * The source of `sub_104C70` is by cadelass, who wrote it from the
 * European build, BCES00052 v01.00, and matched it there.  Here it has the
 * disc's addresses, and callers and callees stand in one file.  The names,
 * the types and the layouts are inferences; a type or a global that two
 * functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

extern "C" void *sub_104C48(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0x68;

    if (*(const int *)(entry + 0x8) == 759)
        return *(void *const *)entry;
    return 0;
}

typedef struct { unsigned state; float start; unsigned char changed; } Timer;

extern struct { char pad[180]; float time; } g_10731D00;

typedef struct { unsigned id; float a,b,c,d; unsigned index; float duration; } Params;

typedef struct { char pad[464]; float value; } Part;

typedef struct { char pad[1360]; Part *part; } Unit;

typedef struct { char pad[16]; Unit *unit; Timer timer; unsigned id; float a,b,c,d; unsigned index; float duration; } Actor;

extern unsigned g_106755B0;

extern "C" void sub_104C70(Actor *a)
{
    Params *p=((Params *)sub_104C48((const char *)a));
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
    a->unit->part->value=0;
    Timer *t=&a->timer;
    t->state=0;
    t->changed=1;
    t->start=g_10731D00.time;
}
