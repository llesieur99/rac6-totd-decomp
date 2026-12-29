/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_3DE88`
 * Address  : 0x0003DE88 (disc)
 * Extent   : 0x0003DE88 .. 0x0003DF60 (216 bytes, 54 instructions)
 * Callee   : `sub_13100`, at 0x00013100 (disc)
 * Callee   : `sub_11950`, at 0x00011950 (disc)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00889F28 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_3DE88.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct Vec {float x,y,z,w;} __attribute__((aligned(16)));
struct Record {Vec rows[9];};
struct Body {Vec rows[4];char pad[160];Vec angles;};
struct Actor {char pad[20];Body *body;};
extern "C" Record *g_10723AC0;
extern "C" float sub_13100(float,float);
extern "C" void sub_11950(Body*,Vec*);
extern "C" void sub_13960(Body*);
extern "C" void sub_3DE88(Actor *p,int index,float height);
extern "C" void sub_3DE88(Actor *p,int index,float height)
{
    Record *r=index==-1?0:&g_10723AC0[index];
    Vec pos=r->rows[3];
    pos.y+=height;
    p->body->rows[3]=pos;
    Vec forward=p->body->rows[2];
    p->body->angles.y=sub_13100(forward.x,forward.z);
    sub_11950(p->body,&p->body->angles);
    sub_13960(p->body);
}
