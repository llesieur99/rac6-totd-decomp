/*
 * Target   : EU (BCES00052)
 * Address  : 0x00125478 (disc)
 * Extent   : 0x00125478 .. 0x00125810 (920 bytes, 230 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_123A0`, at 0x000123A0 (disc)
 * Callee   : `sub_120F0`, at 0x000120F0 (disc)
 * Callee   : `sub_13730`, at 0x00013730 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891C58, 0x00891C5C, 0x00891C64, 0x00891C68, 0x00891C6C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "action_clip.h"

typedef struct Node Node;
typedef struct Player Player;
typedef struct {
    Word kind, variant;
    char pad_8[8];
    float length;
} ClipData;
typedef struct {
    char pad_0[4];
    Node *node;
    char pad_8[8];
    Unit *unit;
    char pad_14[4];
    unsigned char f_18;
    char pad_19[0xB];
    float f_24;
    char pad_28[4];
    unsigned char f_2c;
    unsigned char f_2d;
} Action;

extern void sub_11230(Entry *, Clip *, float, float, float);
extern Player *sub_123A0(Node *);
extern Clip *sub_120F0(Player *);
extern void sub_13730(Player *, float);

void sub_125478(Action *a)
{
    Unit *u;
    Word index;
    Player *player;
    a->f_24 = 0.0f;
    a->f_2c = 0;
    a->f_2d = 1;
    a->f_18 = 0;
    u = a->unit;
    index = pick_clip(u, 35, u->f5b4);
    if (index != -1)
        sub_11230(u->entry, &u->entry->model->clips[index], 0.0f, 1.0f, 0.1f);
    player = sub_123A0(a->node);
    sub_13730(player, ((const ClipData *)sub_13670(sub_120F0(player)))->length / 0.8f);
}
