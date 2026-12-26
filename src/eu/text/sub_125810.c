/*
 * Target   : EU (BCES00052)
 * Address  : 0x00125810 (disc)
 * Extent   : 0x00125810 .. 0x00125C90 (1152 bytes, 288 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_19C178`, at 0x0019C178 (disc)
 * Callee   : `sub_19BF60`, at 0x0019BF60 (disc)
 * Callee   : `sub_11770`, at 0x00011770 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891C58, 0x00891C5C, 0x00891C60, 0x00891C64, 0x00891C68,
 *            0x00891C6C, 0x00891C70, 0x00891C74 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "clip_pick.h"

typedef struct {
    char pad[4];
    Entry *entry;
    char pad8[8];
    Unit *unit;
    char pad14[0x10];
    float timer;
    char pad28[4];
    unsigned char count, flags;
} Action;

typedef struct {
    char pad0[0xE04];
    Word effect;
    char padE08[0x20];
    float along;
} UnitMotion;

typedef struct {
    Entry *entry;
    char pad4[96];
    int value;
    char pad68[22];
    unsigned char enabled;
} __attribute__((aligned(16))) EffectRequest;

extern void sub_11230(Entry *, Clip *, float, float, float);
extern void sub_137E0(EffectRequest *, int);
extern void sub_11070(Word *, EffectRequest *);
extern void sub_19C178(Unit *);
extern void *sub_19BF60(Unit *, int, int);
extern float sub_11770(void *, float, float, int, int);

void sub_125810(Action *a)
{
    Unit *u = a->unit;
    if (a->flags & 1) {
        if (a->timer > 0.8f) {
            a->timer = 0.2f;
            a->flags = (a->flags & ~1) | 2;
            Word i = pick_clip(u, 7, u->f5b4);
            if (i != -1) {
                sub_11230(u->entry, &u->entry->model->clips[i], 0.0f, 1.0f, 0.1f);
            }
            {
                EffectRequest request;
                Word effect;
                sub_137E0(&request, 56);
                request.enabled = 1;
                request.entry = u->entry;
                request.value = 1;
                sub_11070(&effect, &request);
                ((UnitMotion *)u)->effect = effect;
            }
        }
    } else if (a->flags & 2) {
        if (a->timer > 0.2f) {
            sub_19C178(u);
            a->count++;
            a->timer -= 0.2f;
            if (!(a->flags & 4) && a->count > 9) {
                sub_11230(u->entry, &u->entry->model->clips[4], 0.0f, 1.0f, 0.05f);
                a->flags = (a->flags & ~2) | 4;
                void *path = sub_19BF60(u, 0, 0);
                if (path) {
                    ((UnitMotion *)u)->along =
                        sub_11770(path, ((UnitMotion *)u)->along, -2.0f, 1, 0);
                }
            }
        }
    }
}
