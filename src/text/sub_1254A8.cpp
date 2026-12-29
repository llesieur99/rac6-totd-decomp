/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of nine calls and 26 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1254A8`
 * Address  : 0x001254A8 (disc)
 * Extent   : 0x001254A8 .. 0x00125840 (920 bytes, 230 instructions)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_123A0`, at 0x000123A0 (disc)
 * Callee   : `sub_120F0`, at 0x000120F0 (disc)
 * Callee   : `sub_13730`, at 0x00013730 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00891C58, 0x00891C5C, 0x00891C64, 0x00891C68,
 *            0x00891C6C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_1254A8.cpp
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

extern "C" void sub_11230(Entry *, Clip *, float, float, float);
extern "C" Player *sub_123A0(Node *);
extern "C" Clip *sub_120F0(Player *);
extern "C" void sub_13730(Player *, float);

extern "C" void sub_1254A8(Action *a)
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
