/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and seven branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_130380`
 * Address  : 0x00130380 (disc)
 * Extent   : 0x00130380 .. 0x00130578 (504 bytes, 126 instructions)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_1A2690`, at 0x001A2690 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891F7C, 0x00891F80, 0x00891F84, 0x00891F88,
 *            0x00891F8C (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 *
 *     python tools/verify_bodies.py --disc-only sub_130380.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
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
extern "C" unsigned char sub_14000(void *,float *,float);
extern "C" unsigned char sub_1A2690(Unit *);
extern "C" void sub_116A0(Node *,int);
extern "C" void sub_10350(Part *,Part *);
static inline Vec blend(Vec *v,float t)
{
    Vec r;
    r.x=.3f+t*(v->x-.3f);
    r.y=.7f+t*(v->y-.7f);
    r.z=1+t*(v->z-1);
    r.w=0;
    return r;
}
extern "C" void sub_130380(Action *a)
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
        bool ready=u && sub_1A2690(u);
        if (ready) u->table->finish(u);
    }
}
