/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_76F18`
 * Address  : 0x00076F18 (disc)
 * Extent   : 0x00076F18 .. 0x0007704C (308 bytes, 77 instructions)
 * Callee   : `sub_10720`, at 0x00010720 (disc)
 * Callee   : `sub_11180`, at 0x00011180 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_11F30`, at 0x00011F30 (disc)
 * Callee   : `sub_12F50`, at 0x00012F50 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088AEB8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_76F18.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct V {float x,y,z,w;} __attribute__((aligned(16)));
struct Obj {char pad[192]; V basis[3]; V *m; float x,vx,y,vy;};
static inline float dot(const V &a,const V &b){return a.x*b.x+a.y*b.y+a.z*b.z;}
extern "C" {
V sub_11AC0(const V*,const V*);
void sub_10720(V*);
float sub_11180(float),sub_11F30(float);
void sub_12F50(V*,V*,V*);
void sub_76F18(Obj *p,V *v)
{
    V *m=p->m;
    V d;
    d=sub_11AC0(v,m+10);
    sub_10720(&d);
    p->x=0;
    float angle=sub_11180(dot(*v,d));
    if(dot(*v,m[1])>0)angle=-angle;
    p->y=sub_11F30(angle+p->y);
    sub_12F50(p->basis,m+10,&d);
}
}
