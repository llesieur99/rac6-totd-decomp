/*
 * Target   : EU (BCES00052)
 * Address  : 0x00159400 (disc)
 * Extent   : 0x00159400 .. 0x00159540 (320 bytes, 80 instructions)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_10027BD0`, at 0x10027BD0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892924, 0x00892928, 0x0089292C (disc)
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
    char pad8[8];
    Handle source;
} Message;
typedef struct {
    char pad[8];
    char queue[12];
} Unit;
typedef struct { char pad[16]; Unit *unit; char gap[184]; int flag; } Object;

extern const Handle g_10027BF0;
extern const struct { unsigned int hi; unsigned int lo; } g_10027BD0;
extern struct { Entry *entries; char pad4[12]; Word last; } g_1064FC80;

extern Message *sub_12960(char *, int);
extern unsigned char sub_13C10(void *, int);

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

void sub_159400(Object *self)
{
    for (Message *m = sub_12960(self->unit->queue, 106); m; m = m->next) {
        Entry *e = lookup(m->source);
        if (e && e->unit && sub_13C10(e->unit, 185)) {
            self->flag = 1;
            return;
        }
    }
}
