/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_130350`
 * Address  : 0x00130350 (disc)
 * Extent   : 0x00130350 .. 0x00130548 (504 bytes, 126 instructions)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_1A2660`, at 0x001A2660 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891F7C, 0x00891F80, 0x00891F84, 0x00891F88, 0x00891F8C (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 */
typedef struct { char pad_0[121]; unsigned char flags; } Part;
typedef struct {
    char pad_0[0x50];
    unsigned short id;
    char pad_52[0x2E];
    Part *left;
    char pad_84[4];
    Part *right;
} Node;
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) Vec;
typedef struct { char pad[320]; Vec color; } Entry;
typedef struct Unit Unit;
struct Table { char pad[24]; void (*finish)(Unit *); };
struct Unit { struct Table *table; char gap[16]; Entry *entry; };
typedef struct { char pad[4]; Node *node; char gap[8]; Unit *unit; float since; Vec color; unsigned flags; } Action;
extern char g_10731DA0[];
extern unsigned char sub_14000(void *,float *,float);
extern unsigned char sub_1A2660(Unit *);
extern void sub_116A0(Node *,int);
extern void sub_10350(Part *,Part *);
static inline Vec blend(Vec *v,float t)
{
    Vec r;
    r.x=.3f+t*(v->x-.3f);
    r.y=.7f+t*(v->y-.7f);
    r.z=1+t*(v->z-1);
    r.w=0;
    return r;
}
void sub_130350(Action *a)
{
    if (!sub_14000(g_10731DA0,&a->since,1)) {
        Vec c=blend(&a->color,a->since/1.5f);
        c.w=a->since;
        a->unit->entry->color=c;
    } else {
        if (!(a->flags&1)) {
            a->flags|=1;
            sub_116A0(a->node,0);
            Node *n=a->node;
            if (n->id!=65535) {
                Part *left=n->left,*right=n->right;
                sub_10350(left,right);
                if (left) left->flags&=~8;
                if (right) right->flags&=~8;
            }
        }
        Unit *u=a->unit;
        _Bool ready=u && sub_1A2660(u);
        if (ready) u->table->finish(u);
    }
}
