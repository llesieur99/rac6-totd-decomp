/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_78608`
 * Address  : 0x00078608 (disc)
 * Extent   : 0x00078608 .. 0x000786B4 (172 bytes, 43 instructions)
 * Callee   : `sub_12830`, at 0x00012830 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */

struct V {float x,y,z,w;} __attribute__((aligned(16)));
struct Data {char pad[96];V a,b;unsigned char world;};
struct Record {char pad[64];Data *data;};
struct Obj {void **vt;char pad[104];unsigned key;char gap[16];V a,b,center;unsigned char world;};
extern "C" {
Record *sub_12830(unsigned);
void sub_78608(Obj *p,V *m)
{
    Data *data=sub_12830(p->key)->data;
    p->a=data->a;
    p->b=data->b;
    p->world=data->world;
    p->center=m[3];
    ((void(*)(Obj*,V*))p->vt[16])(p,m);
}
}
