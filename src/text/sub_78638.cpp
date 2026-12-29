/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_78638`
 * Address  : 0x00078638 (disc)
 * Extent   : 0x00078638 .. 0x000786E4 (172 bytes, 43 instructions)
 * Callee   : `sub_12830`, at 0x00012830 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_78638.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct V {float x,y,z,w;} __attribute__((aligned(16)));
struct Data {char pad[96];V a,b;unsigned char world;};
struct Record {char pad[64];Data *data;};
struct Obj {void **vt;char pad[104];unsigned key;char gap[16];V a,b,center;unsigned char world;};
extern "C" {
Record *sub_12830(unsigned);
void sub_78638(Obj *p,V *m)
{
    Data *data=sub_12830(p->key)->data;
    p->a=data->a;
    p->b=data->b;
    p->world=data->world;
    p->center=m[3];
    ((void(*)(Obj*,V*))p->vt[16])(p,m);
}
}
