/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and six branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_161C08`
 * Address  : 0x00161C08 (disc)
 * Extent   : 0x00161C08 .. 0x00161CF0 (232 bytes, 58 instructions)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892AFC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_161C08.cpp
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
extern "C" void sub_103E0(void *, bool);

static inline void change(Phase *p, unsigned index)
{
    p->index = index;
    p->fresh = 1;
    p->start = g_10731D00.now;
}

static inline bool cut(Part *p)
{
    return p && (p->flags & 8);
}

static inline bool is(Node *n, unsigned bit)
{
    return (n->flags & bit) != 0;
}
static inline bool whole(Node *n)
{
    return is(n, 2) && is(n, 1) && !cut(n->left) && !cut(n->right);
}

extern "C" void sub_161C08(Action *a)
{
    Phase *p = &a->phase;
    if (p->index == 1) {
        sub_103E0(a->field, whole(a->node));
        change(p, 0);
    }
}
