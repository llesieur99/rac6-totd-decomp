/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_52130`
 * Address  : 0x00052130 (disc)
 * Extent   : 0x00052130 .. 0x000522F8 (456 bytes, 114 instructions)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_51200`, at 0x00051200 (disc)
 * Callee   : `sub_51CF8`, at 0x00051CF8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots   : 0x0088A170, 0x0088A1C0, 0x0088A218, 0x0088A254 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */
struct Self {
    char pad[1752]; unsigned first,second;
    char gap[116]; float time; int field; unsigned flags;
};
extern "C" void sub_103E0(unsigned *,int);
extern "C" void sub_51CF8(Self *,unsigned) __attribute__((visibility("hidden")));
extern "C" void sub_51200(Self *,unsigned) __attribute__((visibility("hidden")));
static inline void stop(Self *p)
{
    sub_103E0(&p->first,0);
    sub_103E0(&p->second,0);
}
extern "C"
void sub_52130(Self *p)
{
    if (p->time>=1.25f && !(p->flags&0x10000)) {
        p->flags|=0x10000;
        stop(p);
    }
    if (p->time>=2.6f && !(p->flags&0x20000)) {
        p->flags|=0x20000;
        stop(p);
    }
    if (p->time>.25f && p->time<1.25f) {
        if (!(p->flags&8)) {
            p->flags|=8;
            sub_51CF8(p,2);
        }
        sub_51200(p,2);
    } else if (p->time>1.5f && p->time<2.6f) {
        if (!(p->flags&16)) {
            p->flags|=16;
            sub_51CF8(p,3);
        }
        sub_51200(p,3);
    }
}
