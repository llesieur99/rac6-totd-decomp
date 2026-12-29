/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 15 calls and 21 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_Z9sub_BA0D8P7Request`
 * Address  : 0x000BA108
 * Extent   : 0x000BA108 .. 0x000BA568 (1120 bytes, 280 instructions)
 * Callee   : `sub_11A50`, at 0x00011A50 (disc)
 * Callee   : `sub_BC720`, at 0x000BC750 (disc)
 * Callee   : `sub_10710`, at 0x00010710 (disc)
 * Callee   : `memcpy`, at 0x00012BB0 (disc)
 * Callee   : `sub_13560`, at 0x00013560 (disc)
 * Callee   : `sub_12710`, at 0x00012710 (disc)
 * Global   : `g_10027BF0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BD0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008900A4, 0x008900A8, 0x008900AC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_BA0D8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

typedef unsigned long long Handle;
struct Vec { float x, y, z, w; } __attribute__((aligned(16)));

struct Unit;
struct Model;
union Matrix;

struct Entry {
    Vec f_0, f_10;
    Vec f_20;
    Vec f_30;
    Unit *unit;
    char pad_44[0x10];
    Model *model;
    unsigned int parent;
    char pad_5c[4];
    float f_60;
    unsigned int f_64;
    unsigned int flags;
    char pad_6c[4];
    Vec f_70;
    char pad_80[0x18];
    Matrix *matrices;
    char pad_9c[0x34];
    float scale;
    char pad_d4[0x3C];
    float f_110;
    char pad_114[0x38];
    float f_14c;
    char pad_150[0x30];
};

struct Unit {
    char *vtable;
    char pad_4[4];
    char queue[12];
    Entry *moby;
};

struct Request {
    Handle owner;
    unsigned int flags;
    char pad_c[4];
    Handle others[3];
    float amount;
    unsigned int kind;
    int level;
    unsigned int options;
    float duration;
    char pad_3c[4];
    Vec f_40, f_50, f_60, f_70;
};

struct Message {
    unsigned int pad_0;
    Message *next;
    char pad_8[8];
    Request request;
    float value;
};

struct State;

struct ShiftInfo {
    int pad;
    int shift;
};

struct EntryPool {
    Entry *entries;
    char pad_4[12];
    unsigned int last;
};

extern "C" {
    extern const Handle g_10027BF0;
    extern const ShiftInfo g_10027BD0;
    extern EntryPool g_1064FC80;

    extern State *sub_11A50(Unit *, int);
    extern void sub_BC720(State *, Request *);
    extern Message *sub_10710(int);
    extern void sub_13560(char *, Message *);
    extern float sub_12710(Request *, int, int);
}

static inline unsigned int extract_bits(Handle h, int shift, Handle mask)
{
    return (h & mask) >> shift;
}

static inline Entry *lookup(Handle h)
{
    unsigned int id = extract_bits(h, g_10027BD0.shift, g_10027BF0);
    unsigned int index = id & 0xFFFF;
    if (index <= g_1064FC80.last) {
        Entry *e = &g_1064FC80.entries[index];
        unsigned int v = e->f_64;
        int different = (int)((v - id) | (id - v)) >> 31;
        return (Entry *)((unsigned int)e & ~different);
    }
    return 0;
}

static inline Unit *resolve(Handle h)
{
    Entry *e = lookup(h);
    return e ? e->unit : 0;
}

static inline void deliver(Unit *u, Message *m)
{
    u->moby->flags |= 0x04000000;
    sub_13560(u->queue, m);
}

static inline void send_value(Unit *u, Request *p, float value)
{
    Message *m = sub_10710(106);
    m->request = *p;
    m->value = value;
    deliver(u, m);
}

int sub_BA0D8(Request *p)
{
    Unit *a, *b, *c, *owner;
    float value;

    if (!p->kind)
        return 0;

    a = resolve(p->others[0]);
    b = resolve(p->others[1]);
    c = resolve(p->others[2]);
    owner = resolve(p->owner);
    if (owner) {
        State *target = sub_11A50(owner, 108);
        if (target)
            sub_BC720(target, p);
        if (!p->kind)
            return 0;
        if (!(p->flags & 0x7E)) {
            Message *m = sub_10710(105);
            m->request = *p;
            deliver(owner, m);
        }
    }
    if (a == b)
        b = 0;
    else if (a == c || b == c)
        c = 0;

    value = sub_12710(p, 0, 0);
    if (a)
        send_value(a, p, value);
    if (b)
        send_value(b, p, value);
    if (c)
        send_value(c, p, value);
    return 1;
}
