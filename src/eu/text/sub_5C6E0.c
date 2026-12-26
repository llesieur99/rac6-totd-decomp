/*
 * Target   : EU (BCES00052)
 * Address  : 0x0005C6E0 (disc)
 * Extent   : 0x0005C6E0 .. 0x0005C858 (376 bytes, 94 instructions)
 * Includes the assembler alignment nop at 0x0005C854.
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Callee   : `sub_11840`, at 0x00011840 (disc)
 * Callee   : `sub_12580`, at 0x00012580 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_5C230`, at 0x0005C230 (disc)
 * Callee   : `sub_5C440`, at 0x0005C440 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A4B8, 0x0088A4BC, 0x0088A4C0, 0x0088A4C4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
struct Table { char pad[64]; char *base; };
struct Obj { char pad[84]; struct Table *table; };
struct Owner;
struct Value { char pad[4]; float x; char gap[128]; unsigned flags; };
struct Vtable { char pad[36]; struct Value *(*get)(struct Owner *,int); };
struct Owner { struct Vtable *vt; char pad[16]; struct Obj *obj; };
struct State { unsigned mode; float time; unsigned char first; };
struct S { char pad[4]; struct Obj *obj; char gap[8]; struct Owner *owner; struct State state; unsigned id; float duration; };
extern int sub_11840(struct Obj *,int,int);
extern void sub_11230(struct Obj *,char *,float,float,float);
static inline int first(struct State *p)
{
    unsigned char value = p->first;
    p->first = 0;
    return value;
}
struct Event { struct Obj *obj; char pad[96]; int flag; char tail[22]; unsigned char active; };
extern __attribute__((visibility("hidden"))) void sub_5C440(struct S *);
extern __attribute__((visibility("hidden"))) void sub_5C230(struct S *,unsigned,unsigned);
extern void sub_12580(struct Obj *,int);
extern void sub_137E0(struct Event *,int);
extern void sub_11070(unsigned *,struct Event *);
extern void sub_116A0(struct Obj *,int);

void sub_5C6E0(struct S *s)
{
    sub_5C440(s);
    struct State *p = &s->state;
    switch (p->mode) {
    case 0:
        if (first(p)) {
            struct Owner *o = s->owner;
            int index = sub_11840(o->obj,13,0);
            struct Obj *obj = o->obj;
            sub_11230(obj,(index << 5)+obj->table->base,0,.5f,.05f);
        }
        break;
    case 1:
        if (first(p)) {
            sub_12580(s->obj,-1);
            sub_5C230(s,0,5);
            struct Owner *o = s->owner;
            struct Event e;
            unsigned result[4];
            sub_137E0(&e,49);
            e.active = 1;
            e.obj = o->obj;
            e.flag = 1;
            sub_11070(result,&e);
            s->id = result[0];
            sub_116A0(s->obj,0);
            s->duration = 1.5f;
        }
        break;
    }
}
