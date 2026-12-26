/*
 * Target   : EU (BCES00052)
 * Address  : 0x0005BF80 (disc)
 * Extent   : 0x0005BF80 .. 0x0005C178 (504 bytes, 126 instructions)
 * Includes the assembler alignment nop at 0x0005C174.
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11840`, at 0x00011840 (disc)
 * Callee   : `sub_5BC08`, at 0x0005BC08 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A474, 0x0088A480, 0x0088A484, 0x0088A488 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
struct Table { char pad[64]; char *base; };
struct Obj { char pad[84]; struct Table *table; };
struct Owner;
struct Value { char pad[4]; float x; char gap[128]; unsigned flags; };
struct Vtable { char pad[36]; struct Value *(*get)(struct Owner *,int); };
struct Owner { struct Vtable *vt; char pad[16]; struct Obj *obj; };
struct State { unsigned mode; float time; unsigned char first; };
struct S { char pad[4]; struct Obj *obj; char gap[8]; struct Owner *owner; struct State state; float limit,duration; };
extern int sub_11840(struct Obj *,int,int);
extern void sub_11230(struct Obj *,char *,float,float,float);
static inline int first(struct State *p)
{
    unsigned char value = p->first;
    p->first = 0;
    return value;
}
extern __attribute__((visibility("hidden"))) void sub_5BC08(struct S *);
static inline void play(struct Obj *o,int offset)
{
    sub_11230(o,o->table->base+offset,0,1,.3f);
}

void sub_5BF80(struct S *s)
{
    sub_5BC08(s);
    struct State *p = &s->state;
    switch (p->mode) {
    case 0: if (first(p)) play(s->owner->obj,928); break;
    case 1: if (first(p)) play(s->owner->obj,960); break;
    case 2: if (first(p)) play(s->owner->obj,992); break;
    case 3: if (first(p)) play(s->owner->obj,1024); break;
    case 4:
        if (first(p)) {
            struct Owner *o = s->owner;
            int index = sub_11840(o->obj,1,0);
            play(o->obj,index << 5);
        }
        break;
    }
}
