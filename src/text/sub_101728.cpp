/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_101728`
 * Address  : 0x00101728 (disc)
 * Extent   : 0x00101728 .. 0x001017E0 (184 bytes, 46 instructions)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Callee   : `sub_12860`, at 0x00012860 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891160, 0x00891178 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_101728.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

typedef struct { unsigned state; float start; unsigned char changed; } Timer;
extern struct { char pad[180]; float time; } g_10731D00;
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec pad,axis,forward,pos; char gap[40]; unsigned flags; } Entry;
typedef struct { char pad[84]; char key[96]; unsigned flags; char gap[416]; char target; } Unit;
typedef struct { int pad; Entry *entry; int unused[2]; Unit *unit; Timer timer; float value; } Action;

static inline void change(Timer *p,unsigned state)
{
    p->state=state;
    p->changed=1;
    p->start=g_10731D00.time;
}
extern "C" int sub_12860(void *);

extern "C" void sub_101728(Action *a)
{
    if (sub_12860(a->unit->key)==-1) {
        a->entry->flags|=0x4000000;
        change(&a->timer,1);
    } else {
        change(&a->timer,0);
    }
    a->value=-1;
}
