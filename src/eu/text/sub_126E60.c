/*
 * Target   : EU (BCES00052)
 * Address  : 0x00126E60 (disc)
 * Extent   : 0x00126E60 .. 0x00127238 (984 bytes, 246 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_123A0`, at 0x000123A0 (disc)
 * Callee   : `sub_120F0`, at 0x000120F0 (disc)
 * Callee   : `sub_19C148`, at 0x0019C148 (disc)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891CFC, 0x00891D08, 0x00891D0C, 0x00891D10, 0x00891D14 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "clip_break.h"

typedef struct Node Node;
typedef struct Player Player;
typedef struct {
    Word kind, variant;
    char pad_8[8];
    float length;
} ClipData;
typedef struct {
    char pad_0[0x14];
    Entry *entry;
    char pad_18[0xC];
    Word sound;
    char pad_28[0xDF4];
    float f_e1c;
    char pad_e20[0x33];
    unsigned char f_e53;
} UnitData;
typedef struct {
    char pad_0[4];
    Node *node;
    char pad_8[8];
    Unit *unit;
    float length;
} Action;
typedef struct {
    Entry *entry;
    char pad_4[96];
    int attached;
    char pad_68[22];
    _Bool enabled;
} __attribute__((aligned(16))) EffectRequest;
typedef struct { unsigned int value; } Key;

extern void sub_11230(Entry *, Clip *, float, float, float);
extern Player *sub_123A0(Node *);
extern Clip *sub_120F0(Player *);
extern void sub_19C148(Unit *, int);
extern void sub_103E0(Word *, int);
extern void sub_137E0(EffectRequest *, int);
extern void sub_11070(Key *, EffectRequest *);

void sub_126E60(Action *a)
{
    Unit *u = a->unit;
    Unit *unit;
    Word index = pick_clip(u, 13, u->f5b4);
    if (index != -1)
        sub_11230(u->entry, &u->entry->model->clips[index], 0.0f, 1.0f, 0.1f);
    unit = a->unit;
    ((UnitData *)unit)->f_e1c = 3.0f;
    a->length = ((const ClipData *)sub_13670(sub_120F0(sub_123A0(a->node))))->length;
    sub_19C148(unit, 0);
    if (((UnitData *)unit)->f_e53) {
        EffectRequest request;
        Key key;
        sub_103E0(&((UnitData *)unit)->sound, 0);
        sub_137E0(&request, 40);
        request.entry = ((UnitData *)unit)->entry;
        request.attached = 1;
        sub_11070(&key, &request);
    }
}
