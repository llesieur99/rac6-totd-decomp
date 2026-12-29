/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of six calls and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_5C578`
 * Address  : 0x0005C578 (disc)
 * Extent   : 0x0005C578 .. 0x0005C710 (408 bytes, 102 instructions)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_1E2060`, at 0x001E2060 (disc)
 * Callee   : `sub_1E8C10`, at 0x001E8C10 (disc)
 * Callee   : `sub_1E8DC0`, at 0x001E8DC0 (disc)
 * Callee   : `sub_3D4E8`, at 0x0003D4E8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A4A0, 0x0088A4AC, 0x0088A4B0, 0x0088A4B4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_5C578.cpp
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

typedef unsigned long long Handle;
struct Node { char pad[48]; float pos[4]; void *body; char gap[32]; unsigned key; char tail[280]; };
struct Pool { struct Node *nodes; char pad[12]; unsigned last; };
extern struct Pool g_1064FC80;
extern const Handle g_10027BE0, g_10027BC0;
static inline struct Node *lookup(Handle h)
{
    unsigned key = (h & g_10027BE0) >> g_10027BC0;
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
extern "C" void sub_3D4E8(struct Owner *);
extern "C" bool sub_11190(Handle *);
extern "C" bool sub_1E8DC0(struct Node *,void *);
extern "C" struct Owner *sub_1E2060(void);
extern "C" void sub_1E8C10(void *,void *);

extern "C" void sub_5C578(struct S *s)
{
    sub_3D4E8(s->owner);
    struct Owner *o = s->owner;
    Handle *h = &o->handle;
    if (sub_11190(h) && sub_1E8DC0(lookup(*h),o->obj)) {
        struct Owner *current = s->owner;
        struct Owner *other = sub_1E2060();
        if (other) sub_1E8C10(other->obj,current->obj);
    }
    struct State *p = &s->state;
    p->mode = 0;
    p->first = 1;
    p->time = g_10731D00->time;
}
