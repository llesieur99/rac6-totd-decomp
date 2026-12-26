/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_6E9A8`
 * Address  : 0x0006E9A8 (disc)
 * Extent   : 0x0006E9A8 .. 0x0006EA84 (220 bytes, 55 instructions)
 * Callee   : `sub_6E7D0`, at 0x0006E7D0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) Vec;
typedef struct { Vec x,y,z; } Basis;
typedef struct { char pad[16]; Basis basis; Vec pos; char gap[112]; Vec origin,delta,copy,previous; } Object;
typedef struct { char pad[48]; Vec pos; char gap[96]; Vec up; } Other;
static inline Vec add(const Vec &a,const Vec &b)
{
    Vec result={a.x+b.x,a.y+b.y,a.z+b.z,a.w+b.w}; return result;
}
extern "C" Vec sub_6E7D0(Object *,void *,const Vec *) __attribute__((visibility("hidden")));
extern "C" Vec sub_6E9A8(Object *self,void *arg);
Vec sub_6E9A8(Object *self,void *arg)
{
    Vec result=add(self->origin,self->copy);
    result=sub_6E7D0(self,arg,&result);
    return result;
}
