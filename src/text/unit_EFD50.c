/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Four functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_EFD50`: a routine of five calls and 26 branches.
 * * `sub_F0118`: a routine of six calls and 26 branches.
 * * `sub_F0490`: a leaf routine.
 * * `sub_F0498`: a routine of two calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_EFD50`
 * Address  : 0x000EFD50 (disc)
 * Extent   : 0x000EFD50 .. 0x000F0118 (968 bytes, 242 instructions)
 * Symbol   : `sub_F0118`
 * Address  : 0x000F0118 (disc)
 * Extent   : 0x000F0118 .. 0x000F0490 (888 bytes, 222 instructions)
 * Symbol   : `sub_F0490`
 * Address  : 0x000F0490 (disc)
 * Extent   : 0x000F0490 .. 0x000F0494 (4 bytes, 1 instructions)
 * Symbol   : `sub_F0498`
 * Address  : 0x000F0498 (disc)
 * Extent   : 0x000F0498 .. 0x000F05CC (308 bytes, 77 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_13CA0`, at 0x00013CA0 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890CEC, 0x00890CF0, 0x00890CF4, 0x00890CF8, 0x00890CFC,
 *            0x00890D00, 0x00890D04, 0x00890D08, 0x00890D0C, 0x00890D10,
 *            0x00890D14 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_EFD50.c
 *
 * The source of `sub_EFD50`, `sub_F0118`, `sub_F0490` and `sub_F0498` is
 * by cadelass, who wrote it from the European build, BCES00052 v01.00, and
 * matched it there.  Here it has the disc's addresses, and callers and
 * callees stand in one file and share their types.  The names, the types
 * and the layouts are inferences.
 *
 * The file is in C, though the game's own files are C++ where these
 * functions lie: the same statements in C++ give other bytes for one of
 * them, and no C++ form that gives the disc's is known (docs/COMPILER.md,
 * the language of the game's files).
 */

#include "clip_scan.h"

/* The same choice with the count read directly through the model and the
 * test of a clip written out: `sub_F0118` is reproduced with this form. */
static inline Word find_clip_of(Unit *u, Word kind, Word variant)
{
    Word first = -1, count = 0, i;
    for (i = 0; i < u->entry->model->count; ++i) {
        const ClipInfo *info = sub_13670(&u->entry->model->clips[i]);
        if (info->kind == kind && info->variant == variant) {
            ++count;
            if (first == -1)
                first = i;
        }
    }
    if (count > 1) {
        Word choice = random_below(count);
        for (i = 0; i < u->entry->model->count; ++i) {
            const ClipInfo *info = sub_13670(&u->entry->model->clips[i]);
            if (info->kind == kind && info->variant == variant) {
                if (choice-- == 0) {
                    first = i;
                    break;
                }
            }
        }
    }
    return first;
}

static inline Word pick_clip_of(Unit *u, Word kind, Word variant)
{
    Word index = find_clip_of(u, kind, variant);
    if (index == -1)
        index = find_clip_of(u, kind, 0);
    return index;
}
#include "actor_bounds.h"

typedef struct {
    char pad_0[4];
    Entry *entry;
    char pad_8[8];
    Unit *unit;
    Phase phase;
    float length;
    float delay;
    char pad_28[4];
    _Bool pending;
} Action;

typedef struct {
    char pad_0[0x10];
    Body *body;
    char pad_14[0xC];
    float delay;
    char pad_24[4];
    float elapsed;
    _Bool pending;
} Pacer;

void sub_11230(Entry *, Clip *, float, float, float);
void sub_13CA0(Entry *, Clip *, float);

static inline float random_between(float low, float high)
{
    float unit = (next_random() >> 7) * (1.f / 16777216.f);
    return unit * (high - low) + low;
}

void sub_EFD50(Action *a)
{
    Word random = next_random();
    float unit = (random >> 7) * (1.f / 16777216.f);
    a->delay = unit * (4.0f - 0.3f) + 0.3f;
    Unit *u = a->unit;
    Word i = pick_clip(u, 1, u->f5b4);
    sub_11230(a->entry, &a->entry->model->clips[i], 0.0f, 1.0f, 0.2f);
    change(&a->phase, 0);
}

void sub_F0118(Action *a)
{
    if (a->pending) {
        Unit *u = a->unit;
        Word i = pick_clip_of(u, 31, u->f5b4);
        sub_13CA0(a->entry, &a->entry->model->clips[i], 0.05f);
        a->pending = 0;
    }
}

void sub_F0490(Action *a)
{
    sub_F0118(a);
}

void sub_F0498(Pacer *a)
{
    Body *body = a->body;
    aim(body, &body->f_580, 0);
    a->delay = random_between(6.0f, 22.0f);
    a->elapsed = 0.0f;
    a->pending = 0;
    sub_F0118((Action *)a);
    sub_EFD50((Action *)a);
}
