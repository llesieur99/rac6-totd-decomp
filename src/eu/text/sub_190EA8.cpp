/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_190EA8`
 * Address  : 0x00190EA8 (disc)
 * Extent   : 0x00190EA8 .. 0x00191028 (384 bytes, 95 instructions plus trailing alignment nop)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */

struct Request {
    void *entry;
    char pad4[96];
    int count;
    char pad68[16];
    short index;
    char pad7a[4];
    unsigned char enabled;
} __attribute__((aligned(16)));
extern "C" {
void sub_137E0(Request *, int);
void sub_11070(void *, Request *);
}


struct Actor {
    char pad[20]; void *entry; char pad18[1580];
    unsigned a,b; char gap[612]; unsigned flags; char gap2[28]; float counter;
};
extern "C" void sub_103E0(unsigned *,int);
extern "C"
void sub_190EA8(Actor *p,int enabled)
{
    unsigned off,on;
    if (enabled) {
        if (p->flags & 64) return;
        p->flags |= 64;
        p->counter = 0.f;
        sub_103E0(&p->a,0);
        Request r;
        sub_137E0(&r,131);
        r.index=1; r.enabled=1; r.entry=p->entry; r.count=1;
        sub_11070(&on,&r);
        p->b=on;
    } else {
        if (!(p->flags & 64)) return;
        p->flags &= ~64u;
        sub_103E0(&p->b,0);
        Request r;
        sub_137E0(&r,131);
        r.index=0; r.enabled=1; r.entry=p->entry; r.count=1;
        sub_11070(&off,&r);
        p->a=off;
    }
}
