/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 1 callee.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C2F20`
 * Address  : 0x000C2F20
 * Extent   : 0x000C2F20 .. 0x000C3578 (1624 bytes, 406 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008901EC, 0x00890210 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 *
 * The caller at 0x150B28 supplies kinds 21 and 24 and uses the returned
 * index at a stride of 32 bytes. Names describe the observed accesses.
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

#include "actor.h"

struct ClipInfo {
    Word kind, variant;
};

extern "C" const ClipInfo *sub_13670(Clip *);
extern "C" Word sub_C2F20(Unit *, Word, Word);

static inline unsigned short clip_count(Unit *u)
{
    return u->entry->model->count;
}

static inline const ClipInfo *info_of(Unit *u, Word i)
{
    return sub_13670(&u->entry->model->clips[i]);
}

static inline int same(const ClipInfo *info, Word kind, Word variant)
{
    if (info->kind != kind)
        return 0;
    return info->variant == variant;
}

static inline Word find_clip(Unit *u, Word kind, Word variant)
{
    Word first = -1, count = 0, i;
    for (i = 0; i < clip_count(u); ++i) {
        if (same(info_of(u, i), kind, variant)) {
            if (first == -1)
                first = i;
            ++count;
        }
    }

    if (count > 1) {
        Word choice = next_random() % count;
        for (i = 0; i < clip_count(u); ++i) {
            if (same(info_of(u, i), kind, variant) && choice-- == 0)
                return i;
        }
    }
    return first;
}

static inline Word pick_clip(Unit *u, Word kind, Word variant)
{
    Word index = find_clip(u, kind, variant);
    if (index == -1)
        index = find_clip(u, kind, 0);
    return index;
}

static inline long long differ(unsigned long long x, unsigned long long y)
{
    return (long long)((x - y) | (y - x)) >> 63;
}

static inline Word select(long long mask, Word a, Word b)
{
    return b - ((b - a) & mask);
}

static inline Word prefer(Word a, Word b)
{
    return select(differ(a, (Word)-1), a, b);
}

/* Both searches may advance the random state, even on a first hit. */
Word sub_C2F20(Unit *unit, Word first, Word second)
{
    Word swap = (next_random() >> 15) & 1;
    Word first_kind = select(-swap, first, second);
    Word second_kind = select(-swap, second, first);
    Word chosen = pick_clip(unit, first_kind, unit->f5b4);
    Word alternate = pick_clip(unit, second_kind, unit->f5b4);
    return prefer(chosen, alternate);
}
