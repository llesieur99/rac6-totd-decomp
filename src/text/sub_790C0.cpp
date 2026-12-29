/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_790C0`
 * Address  : 0x000790C0 (disc)
 * Extent   : 0x000790C0 .. 0x000791B0 (240 bytes, 60 instructions)
 * Callee   : `sub_10620`, at 0x00010620 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088AFAC, 0x0088AFB0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_790C0.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct V {float x,y,z,w;} __attribute__((aligned(16)));
struct Basis {vector float a,b,c;};
struct Input {char pad[8400];Basis basis;V pos;};
struct Obj {void **vt;char pad[12];Basis basis;V pos;char gap[36];float a,b,c,d,e;};
struct Record {char pad[20];int a;char gap[20];float b;char gap2[4];int c;char gap3[20];float d;char gap4[4];int type;};
extern "C" {
Record *sub_10620(Obj*);
void sub_790C0(Obj *p,Input *m)
{
    Record *r=sub_10620(p);
    r->a=6;r->b=.4f;r->c=6;r->d=.4f;r->type=18;
    p->a=0;p->b=6;p->c=0;p->d=6;p->e=0;
    p->basis=m->basis;
    p->pos=m->pos;
    ((void(*)(Obj*,Input*))p->vt[16])(p,m);
}
}
