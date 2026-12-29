/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Names and layouts are provisional.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_17AC68`
 * Address  : 0x0017AC68 (disc)
 * Extent   : 0x0017AC68 .. 0x0017AD10 (168 bytes, 42 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893118, 0x00893128, 0x0089312C, 0x008931A8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_17AC68.cpp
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

typedef struct { char data[32]; } Clip;
typedef struct { char pad[0x40]; Clip *clips; } Model;
typedef struct { char pad[0x54]; Model *model; } Entry;
typedef struct {
    char pad0[0x14];
    Entry *entry;
    char pad18[0x7f4];
    unsigned char kind;
} Unit;

extern "C" void sub_11230(Entry *, Clip *, float, float, float);

extern "C" float sub_17AC68(Unit *u)
{
    float time;
    int clip;
    switch (u->kind) {
    case 0:
        clip = 10;
        time = 0.5f;
        break;
    case 1:
        clip = 20;
        time = 0.35f;
        break;
    case 2:
        clip = 21;
        time = 0.35f;
        break;
    default:
        clip = 0;
        time = 0.0f;
        break;
    }
    sub_11230(u->entry, &u->entry->model->clips[clip], 0.0f, 1.0f, 0.0f);
    return time;
}
