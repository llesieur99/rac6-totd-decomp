/*
 * Target   : EU (BCES00052)
 * Address  : 0x00061478 (disc)
 * Extent   : 0x00061478 .. 0x000617A8 (816 bytes, 204 instructions)
 * Callee   : `sub_13250`, at 0x00013250 (disc)
 * Callee   : `sub_11CD0`, at 0x00011CD0 (disc)
 * Callee   : `sub_10460`, at 0x00010460 (disc)
 * Callee   : `sub_14220`, at 0x00014220 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_11870`, at 0x00011870 (disc)
 * Callee   : `sub_13DC0`, at 0x00013DC0 (disc)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_BBAB8`, at 0x000BBAB8 (disc)
 * Callee   : `sub_BBB48`, at 0x000BBB48 (disc)
 * Callee   : `sub_BB9A8`, at 0x000BB9A8 (disc)
 * Callee   : `sub_BAE18`, at 0x000BAE18 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A654, 0x0088A65C, 0x0088A660, 0x0088A664 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "FPU.h"
#include "../text/actor.h"

typedef struct {
    char pad[20];
    Entry *entry;
    char gap[60];
    float amount;
    char gap88[52];
    Word key;
    Phase phase;
    Word effect;
    char gap160[16];
    float height, width, start, end, duration;
} Object;
typedef struct { char data[16]; } Iterator;
typedef struct {
    HandleRef source[3];
    float amount;
    int a, b, c;
    float scale;
} Reaction;
extern void *sub_13250(Word);
extern void sub_11CD0(Iterator *);
extern void sub_10460(Iterator *, void *);
extern Entry *sub_14220(Iterator *);
extern Entry *sub_11870(Iterator *);
extern void sub_13DC0(Iterator *);
extern Vec sub_11AC0(Vec *, Vec *);
extern void sub_103E0(Word *, int);
extern void sub_BBAB8(Reaction *);
extern void sub_BBB48(Reaction *, Entry *, int);
extern void sub_BB9A8(Reaction *, float, int, int, int, float);
extern unsigned char sub_BAE18(Entry *, Reaction *, Vec, void *);

static inline Vec subtract(const Vec *a, const Vec *b)
{
    return (Vec){a->x-b->x, a->y-b->y, a->z-b->z, a->w-b->w};
}

void sub_61478(Object *o)
{
    Phase *p = &o->phase;
    if (p->index != 0)
        return;
    float t = (o->duration - (g_10731D00.now-p->start)) / o->duration;
    float radius = t*(o->start-o->end)+o->end;
    float high = radius + o->width*0.5f, low = radius + o->width*(-0.5f);
    float top = o->entry->pos.y + o->height;
    void *list = sub_13250(o->key);
    if (list) {
        Iterator it;
        sub_11CD0(&it);
        sub_10460(&it, list);
        for (Entry *e = sub_14220(&it); e; e = sub_11870(&it)) {
            Vec axis;
            Vec delta = subtract(&e->pos, &o->entry->pos);
            axis = *(Vec *)(o->entry->pad+16);
            delta = sub_11AC0(&delta, &axis);
            float d = ppu_sqrt(delta.x*delta.x + delta.y*delta.y + delta.z*delta.z);
            float y = e->pos.y;
            if (low <= d && high >= d && top >= y) {
                Reaction r;
                sub_BBAB8(&r);
                sub_BBB48(&r, o->entry, 1);
                sub_BB9A8(&r, o->amount, 1, 0, 2, 0.0f);
                sub_BAE18(e, &r, delta, 0);
            }
        }
        sub_13DC0(&it);
    }
    if (g_10731D00.now-p->start >= o->duration) {
        sub_103E0(&o->effect, 0);
        change(p, 1);
    }
}
