/*
 * Target   : EU (BCES00052)
 * Address  : 0x00161BD8 (disc)
 * Extent   : 0x00161BD8 .. 0x00161CC0 (232 bytes, 58 instructions)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892AFC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct { unsigned index; float start; unsigned char fresh; } Phase;
typedef struct { char pad[121]; unsigned char flags; } Part;
typedef struct {
    char pad[0x68];
    unsigned flags;
    char pad6c[0x14];
    Part *left;
    char pad84[4];
    Part *right;
} Node;
typedef struct {
    char pad[4];
    Node *node;
    char pad8[12];
    Phase phase;
    char pad20[4];
    char field[4];
} Action;

extern struct { char pad[180]; float now; } g_10731D00;
extern void sub_103E0(void *, _Bool);

static inline void change(Phase *p, unsigned index)
{
    p->index = index;
    p->fresh = 1;
    p->start = g_10731D00.now;
}

static inline _Bool cut(Part *p)
{
    return p && (p->flags & 8);
}

static inline _Bool is(Node *n, unsigned bit)
{
    return (n->flags & bit) != 0;
}
static inline _Bool whole(Node *n)
{
    return is(n, 2) && is(n, 1) && !cut(n->left) && !cut(n->right);
}

void sub_161BD8(Action *a)
{
    Phase *p = &a->phase;
    if (p->index == 1) {
        sub_103E0(a->field, whole(a->node));
        change(p, 0);
    }
}
