/*
 * Target   : EU (BCES00052)
 * Address  : 0x00126CF8 (disc)
 * Extent   : 0x00126CF8 .. 0x00126E60 (360 bytes, 90 instructions)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Callee   : `sub_12580`, at 0x00012580 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_1A10D0`, at 0x001A10D0 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891CFC, 0x00891D00, 0x00891D04, 0x00891D08 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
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
typedef struct {
    char pad_0[0x14];
    Node *node;
} Unit;
typedef struct {
    char pad_0[4];
    Node *node;
    char pad_8[8];
    Unit *unit;
    float since;
} Action;
typedef struct {
    Node *node;
    char pad_4[96];
    int attached;
    char pad_68[22];
    _Bool enabled;
} __attribute__((aligned(16))) EffectRequest;
typedef struct { unsigned int value; } Key;

extern char g_10731DA0[];
extern void sub_1A10D0(Unit *, float, float);
extern unsigned char sub_14000(void *, float *, float);
extern void sub_12580(Node *, int);
extern void sub_137E0(EffectRequest *, int);
extern void sub_11070(Key *, EffectRequest *);
extern void sub_116A0(Node *, int);
extern void sub_10350(Part *, Part *);

void sub_126CF8(Action *a)
{
    _Bool ready;
    if (!a->unit)
        return;
    sub_1A10D0(a->unit, 0.1f, 0.1f);
    ready = a->since > -100.0f && sub_14000(g_10731DA0, &a->since, 1.0f);
    if (ready) {
        Node *n;
        Unit *u;
        a->since = -100.0f;
        sub_12580(a->node, -1);
        u = a->unit;
        {
            EffectRequest request;
            Key key;
            sub_137E0(&request, 49);
            request.node = u->node;
            request.attached = 1;
            sub_11070(&key, &request);
        }
        sub_116A0(a->node, 0);
        n = a->node;
        if (n->id != 0xFFFF) {
            Part *left = n->left, *right = n->right;
            sub_10350(left, right);
            if (left)
                left->flags &= ~8;
            if (right)
                right->flags &= ~8;
        }
    }
}
