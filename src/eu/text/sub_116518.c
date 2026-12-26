/*
 * Target   : EU (BCES00052)
 * Address  : 0x00116518 (disc)
 * Extent   : 0x00116518 .. 0x00116610 (248 bytes, 62 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_1161D0`, at 0x001161D0 (disc)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008917B8, 0x008917BC, 0x008917C4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct { char pad[121]; unsigned char flags; } Part;
typedef struct { char pad[64]; char *clips; } Model;
typedef struct {
    char pad[80]; unsigned short id; char gap[2]; Model *model;
    char gap2[40]; Part *left; char gap3[4]; Part *right;
} Node;
typedef struct { char pad[1360]; unsigned value; } Unit;
typedef struct { char pad[4]; Node *node; char gap[8]; Unit *unit; unsigned value; } Owner;
extern void sub_11230(Node *, char *, float, float, float);
extern void sub_1161D0(unsigned long long) __attribute__((visibility("hidden")));
extern void sub_10350(Part *, Part *);
void sub_116518(Owner *a)
{
    sub_11230(a->node, a->node->model->clips+544, 0, 1, 0.05f);
    sub_1161D0((unsigned)a);
    Node *n = a->node;
    if (n->id != 65535) {
        Part *l = n->left, *r = n->right;
        sub_10350(l,r);
        if (l) l->flags &= ~8;
        if (r) r->flags &= ~8;
    }
    Unit *u = a->unit;
    a->value = u->value;
    u->value = 0;
}
