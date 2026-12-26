/*
 * Target   : EU (BCES00052)
 * Address  : 0x0013E508 (disc)
 * Extent   : 0x0013E508 .. 0x0013E640 (312 bytes, 78 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_13E080`, at 0x0013E080 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892358, 0x00892360, 0x00892364 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct { char data[32]; } Clip;
typedef struct { char pad[64]; Clip *clips; } Model;
typedef struct Part { char pad[121]; unsigned char flags; } Part;
typedef struct Entry {
    char pad[80];
    unsigned short id;
    char pad52[2];
    Model *model;
    char pad58[40];
    Part *first;
    char pad84[4];
    Part *second;
} Entry;
typedef struct Unit Unit;
typedef struct { char pad[60]; _Bool (*ready)(Unit *); } Table;
struct Unit { Table *table; char pad4[16]; Entry *entry; char pad18[0x538]; unsigned int chaser; };
typedef struct { char pad[4]; Entry *entry; char pad8[8]; Unit *unit; unsigned int chaser; } State;
extern void sub_11230(Entry *, Clip *, float, float, float);
extern void sub_10350(Part *, Part *);
extern void sub_13E080(unsigned long long) __attribute__((visibility("hidden")));

void sub_13E508(State *s)
{
    Entry *e;
    Unit *u;
    u = s->unit;
    if (!u->table->ready(u))
        sub_11230(s->entry, &s->entry->model->clips[17], 0.0f, 1.0f, 0.05f);
    sub_13E080((unsigned int)s);
    e = s->entry;
    if (e->id != 0xFFFF) {
        Part *a = e->first;
        Part *b = e->second;
        sub_10350(a, b);
        if (a)
            a->flags &= ~8;
        if (b)
            b->flags &= ~8;
    }
    u = s->unit;
    s->chaser = u->chaser;
    u->chaser = 0;
}
