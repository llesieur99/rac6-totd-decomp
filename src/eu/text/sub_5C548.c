/*
 * Target   : EU (BCES00052)
 * Address  : 0x0005C548 (disc)
 * Extent   : 0x0005C548 .. 0x0005C6E0 (408 bytes, 102 instructions)
 * Global   : `g_10027BD0`, at 0x10027BD0 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_1E2030`, at 0x001E2030 (disc)
 * Callee   : `sub_1E8BE0`, at 0x001E8BE0 (disc)
 * Callee   : `sub_1E8D90`, at 0x001E8D90 (disc)
 * Callee   : `sub_3D4B8`, at 0x0003D4B8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A4A0, 0x0088A4AC, 0x0088A4B0, 0x0088A4B4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef unsigned long long Handle;
struct Node { char pad[48]; float pos[4]; void *body; char gap[32]; unsigned key; char tail[280]; };
struct Pool { struct Node *nodes; char pad[12]; unsigned last; };
extern struct Pool g_1064FC80;
extern const Handle g_10027BF0, g_10027BD0;
static inline struct Node *lookup(Handle h)
{
    unsigned key = (h & g_10027BF0) >> g_10027BD0;
    unsigned index = key & 65535;
    if (index > g_1064FC80.last) return 0;
    struct Node *n = &g_1064FC80.nodes[index];
    int mask = (int)((n->key-key)|(key-n->key)) >> 31;
    return (struct Node *)((unsigned)n & ~mask);
}
struct Owner { char pad[20]; void *obj; char gap[1576]; Handle handle; };
struct State { unsigned mode; float time; unsigned char first; };
struct S { char pad[16]; struct Owner *owner; struct State state; };
struct Clock { char pad[180]; float time; };
extern struct Clock g_10731D00[];
extern void sub_3D4B8(struct Owner *);
extern _Bool sub_11190(Handle *);
extern _Bool sub_1E8D90(struct Node *,void *);
extern struct Owner *sub_1E2030(void);
extern void sub_1E8BE0(void *,void *);

void sub_5C548(struct S *s)
{
    sub_3D4B8(s->owner);
    struct Owner *o = s->owner;
    Handle *h = &o->handle;
    if (sub_11190(h) && sub_1E8D90(lookup(*h),o->obj)) {
        struct Owner *current = s->owner;
        struct Owner *other = sub_1E2030();
        if (other) sub_1E8BE0(other->obj,current->obj);
    }
    struct State *p = &s->state;
    p->mode = 0;
    p->first = 1;
    p->time = g_10731D00->time;
}
