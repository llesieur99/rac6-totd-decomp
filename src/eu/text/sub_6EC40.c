/*
 * Target   : EU (BCES00052)
 * Address  : 0x0006EC40 (disc)
 * Extent   : 0x0006EC40 .. 0x0006ED60 (288 bytes, 72 instructions)
 * Callee   : `sub_11600`, at 0x00011600 (disc)
 * Callee   : `sub_11D50`, at 0x00011D50 (disc)
 * Callee   : `sub_683F8`, at 0x000683F8 (disc)
 * Callee   : `sub_6DC60`, at 0x0006DC60 (disc)
 * Callee   : `sub_6EB78`, at 0x0006EB78 (disc)
 * Global   : `g_1006036C`, at 0x1006036C (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088AC04, 0x0088AC14, 0x0088AC64 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -mno-sum-in-toc
 * The retail slot holds the base of g_1006036C. The default profile
 * folds the 20-byte field offset into that slot (0x10060380).
 */
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) Vec;
typedef struct { void *base; unsigned id; char pad[60]; int index; float val; } State;
typedef struct { char gap[96]; float value; char pad[16]; State state; char pad2[64]; Vec up; char gap2[8]; unsigned a,b,unused,c; float timer,distance,initial; char gap3[16]; float scale; unsigned char flag; } Object;
typedef struct { char pad[160]; Vec up; } Other;
typedef struct { char pad[80]; unsigned id; } Record;
typedef struct Service Service;
struct Service { float (**methods)(Service *); };
extern char g_1006036C[];
extern Record *sub_683F8(Other *);
extern void sub_11600(State *);
extern Service *sub_11D50(void);
extern void sub_6EB78(Object *,Record *) __attribute__((visibility("hidden")));
extern void sub_6DC60(Object *,Other *,Record *) __attribute__((visibility("hidden")));
void sub_6EC40(Object *self,Other *other)
{
    Record *r=sub_683F8(other);
    self->a=0;
    self->b=0;
    self->c=0;
    unsigned id=r->id;
    State *s=&self->state;
    s->base=g_1006036C+20;
    s->id=id;
    s->index=-1;
    s->val=5;
    sub_11600(s);
    Service *service=sub_11D50();
    self->value=service->methods[12](service);
    self->up=other->up;
    sub_6EB78(self,r);
    self->distance=self->initial;
    if(!self->flag) sub_6DC60(self,other,r);
    self->scale=1;
}
