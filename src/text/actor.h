typedef unsigned int Word;
typedef unsigned long long Handle;
typedef struct { Handle v; } HandleRef;
typedef struct Vec { float x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct Clip { char data[32]; } Clip;
typedef struct Model {
    char pad[0x16];
    unsigned short count;
    char pad18[0x28];
    Clip *clips;
} Model;

typedef struct Unit Unit;
typedef struct Entry {
    char pad[0x30];
    Vec pos;
    Unit *unit;
    char pad44[0x10];
    Model *model;
    char pad58[12];
    Word id;
    char pad68[8];
    Vec point;
    char pad80[0x100];
} Entry;

struct Unit {
    struct UnitTable *table;
    char pad4[16];
    Entry *entry;
    char pad18[0x50];
    char channel[1];
    char pad69[0x1ef];
    union { Handle handle; HandleRef ref; };
    char pad260[0x2f0];
    Word f550;
    char pad554[0x60];
    Word f5b4;
    char pad5b8[12];
    Unit *target;
    Entry *f5c8;
    char pad5cc[0x30];
    float f5fc;
    char pad600[0x20];
    char f620[0x245];
    unsigned char f865;
};

typedef struct State {
    unsigned char pad[4];
    float value;
} State;
struct UnitTable {
    char pad[36];
    State *(*get)(Unit *, int);
    char pad28[0x30];
    int (*select)(Unit *, int);
};

typedef struct Phase {
    Word index;
    float start;
    unsigned char fresh;
} Phase;
typedef struct Controller {
    char pad[40];
    Handle handle;
    Word index;
    float f34, f38, f3c;
} Controller;
typedef struct Actor {
    struct ActorTable *table;
    char pad4[12];
    Unit *unit;
    char pad14[8];
    Word state, f20;
    float f24;
    Word f28;
    Phase phase;
    Controller controller;
    char pad78[8];
    Entry *selected;
} Actor;
struct ActorTable {
    char pad[36];
    Word (*query)(Actor *);
};

#ifdef __cplusplus
extern "C" {
#endif
extern unsigned char sub_1DED8(Unit *);
extern void sub_1A2A0(Actor *);
#ifdef __cplusplus
}
#endif

extern const Handle g_10027BE0, g_10027BC0, g_10027BE8, g_10027BF0;
extern struct Pool {
    Entry *entries;
    char pad4[12];
    Word last;
} g_1064FC80;
extern struct Clock {
    char pad[0xa4];
    float step;
    char pad_a8[0xc];
    float now;
} g_10731D00;

static inline Entry *lookup(HandleRef h)
{
    Word id = (g_10027BE0 & h.v) >> g_10027BC0;
    Word index = id & 0xffff;
    if (index <= g_1064FC80.last) {
        Entry *entry = &g_1064FC80.entries[index];
        Word v = entry->id;
        int different = (int)((v - id) | (id - v)) >> 31;
        return (Entry *)((Word)entry & ~different);
    }
    return 0;
}

static inline void change(Phase *p, Word index)
{
    p->index = index;
    p->fresh = 1;
    p->start = g_10731D00.now;
}

extern Word g_106755B0;
static inline Word next_random(void)
{
    g_106755B0 = (g_106755B0 * 214013u + 2531011u) >> 1;
    return g_106755B0;
}
