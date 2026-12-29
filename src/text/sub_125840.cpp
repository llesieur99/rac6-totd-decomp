/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 11 calls and 31 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_125840`
 * Address  : 0x00125840 (disc)
 * Extent   : 0x00125840 .. 0x00125CC0 (1152 bytes, 288 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_19C1A8`, at 0x0019C1A8 (disc)
 * Callee   : `sub_19BF90`, at 0x0019BF90 (disc)
 * Callee   : `sub_11770`, at 0x00011770 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891C58, 0x00891C5C, 0x00891C60, 0x00891C64, 0x00891C68,
 *            0x00891C6C, 0x00891C70, 0x00891C74 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_125840.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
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

extern "C" void sub_11230(Entry *, Clip *, float, float, float);
extern "C" void sub_137E0(EffectRequest *, int);
extern "C" void sub_11070(Word *, EffectRequest *);
extern "C" void sub_19C1A8(Unit *);
extern "C" void *sub_19BF90(Unit *, int, int);
extern "C" float sub_11770(void *, float, float, int, int);

extern "C" void sub_125840(Action *a)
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
            sub_19C1A8(u);
            a->count++;
            a->timer -= 0.2f;
            if (!(a->flags & 4) && a->count > 9) {
                sub_11230(u->entry, &u->entry->model->clips[4], 0.0f, 1.0f, 0.05f);
                a->flags = (a->flags & ~2) | 4;
                void *path = sub_19BF90(u, 0, 0);
                if (path) {
                    ((UnitMotion *)u)->along =
                        sub_11770(path, ((UnitMotion *)u)->along, -2.0f, 1, 0);
                }
            }
        }
    }
}
