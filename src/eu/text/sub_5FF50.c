/*
 * Target   : EU (BCES00052)
 * Address  : 0x0005FF50 (disc)
 * Extent   : 0x0005FF50 .. 0x00060088 (312 bytes, 78 instructions)
 * The retail extent includes the alignment nop at 0x00060084.
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_5FC58`, at 0x0005FC58 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_10027BD0`, at 0x10027BD0 (disc)
 * Global   : `g_101AFFD8`, at 0x101AFFD8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A608, 0x0088A610, 0x0088A614, 0x0088A618, 0x0088A61C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef unsigned int Word;
typedef unsigned long long Handle;
typedef struct {
    char pad[0x40];
    void *unit;
    char pad44[0x20];
    Word id;
    char pad68[0x118];
} Entry;
typedef struct Message {
    int kind;
    void *next;
    char pad8[24];
    Handle source;
} Message;
typedef struct {
    char pad[8];
    char queue[12];
} Object;

extern const Handle g_10027BF0;
extern const struct { unsigned int hi; unsigned int lo; } g_10027BD0;
extern struct { Entry *entries; char pad4[12]; Word last; } g_1064FC80;
extern int g_101AFFD8;

extern Message *sub_12960(char *, int);
extern unsigned char sub_13C10(void *, int);
extern void sub_5FC58(Object *, void *, float) __attribute__((visibility("hidden")));

static inline Entry *lookup(Handle h)
{
    Word id = (g_10027BF0 & h) >> g_10027BD0.lo;
    Word index = id & 0xffff;
    if (index <= g_1064FC80.last) {
        Entry *entry = &g_1064FC80.entries[index];
        Word v = entry->id;
        int different = (int)((v - id) | (id - v)) >> 31;
        return (Entry *)((Word)entry & ~different);
    }
    return 0;
}

void sub_5FF50(Object *self)
{
    for (Message *m = sub_12960(self->queue, 105); m; m = m->next) {
        Entry *e = lookup(m->source);
        if (!e->unit || !sub_13C10(e->unit, 1316)) {
            sub_5FC58(self, 0, 0.25f);
            g_101AFFD8++;
        }
    }
}
