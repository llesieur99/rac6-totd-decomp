/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_79090`
 * Address  : 0x00079090 (disc)
 * Extent   : 0x00079090 .. 0x00079180 (240 bytes, 60 instructions)
 * Callee   : `sub_10620`, at 0x00010620 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088AFAC, 0x0088AFB0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */

struct V {float x,y,z,w;} __attribute__((aligned(16)));
struct Basis {vector float a,b,c;};
struct Input {char pad[8400];Basis basis;V pos;};
struct Obj {void **vt;char pad[12];Basis basis;V pos;char gap[36];float a,b,c,d,e;};
struct Record {char pad[20];int a;char gap[20];float b;char gap2[4];int c;char gap3[20];float d;char gap4[4];int type;};
extern "C" {
Record *sub_10620(Obj*);
void sub_79090(Obj *p,Input *m)
{
    Record *r=sub_10620(p);
    r->a=6;r->b=.4f;r->c=6;r->d=.4f;r->type=18;
    p->a=0;p->b=6;p->c=0;p->d=6;p->e=0;
    p->basis=m->basis;
    p->pos=m->pos;
    ((void(*)(Obj*,Input*))p->vt[16])(p,m);
}
}
