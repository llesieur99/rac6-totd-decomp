/*
 * The clip table of a unit and the choice of a clip: the form of clip_scan.h
 * with the count of the second scan read through model_count(u->entry->model).
 * EU (BCES00052). Names and layouts are provisional.
 */
#ifndef EU_CLIP_SCAN_MIXED_H
#define EU_CLIP_SCAN_MIXED_H
#include "actor.h"

typedef struct { Word kind, variant; } ClipInfo;
extern const ClipInfo *sub_13670(Clip *);
extern Word sub_14A48(Unit *, int);

static inline Model *unit_model(Unit *u) { return u->entry->model; }
static inline Word model_count(Model *m) { return m->count; }
static inline Word clip_count(Unit *u) { return model_count(unit_model(u)); }

static inline int matches(const ClipInfo *c, Word kind, Word variant)
{
    return c->kind == kind && c->variant == variant;
}

static inline Word random_below(Word n)
{
    g_106755B0 = (g_106755B0 * 214013u + 2531011u) >> 1;
    return g_106755B0 % n;
}

/* The index of the clip of this kind and variant: the first one or, when
 * there is more than one, a random one of them; -1 when there is none. */
static inline Word find_clip(Unit *u, Word kind, Word variant)
{
    Word first = -1, count = 0, i;
    for (i = 0; i < clip_count(u); ++i) {
        const ClipInfo *info = sub_13670(&u->entry->model->clips[i]);
        if (matches(info, kind, variant)) {
            ++count;
            if (first == -1)
                first = i;
        }
    }
    if (count > 1) {
        Word choice = random_below(count);
        for (i = 0; i < model_count(u->entry->model); ++i) {
            const ClipInfo *info = sub_13670(&u->entry->model->clips[i]);
            if (matches(info, kind, variant)) {
                if (choice-- == 0) {
                    first = i;
                    break;
                }
            }
        }
    }
    return first;
}

/* The same, and variant 0 when there is no clip of that variant. */
static inline Word pick_clip(Unit *u, Word kind, Word variant)
{
    Word index = find_clip(u, kind, variant);
    if (index == -1)
        index = find_clip(u, kind, 0);
    return index;
}
#endif
