/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_E9B00`
 * Address  : 0x000E9B00 (disc)
 * Extent   : 0x000E9B00 .. 0x000E9BB8 (184 bytes, 46 instructions)
 * Callee   : `sub_D20B0`, at 0x000D20B0 (disc)
 * Callee   : `sub_D2548`, at 0x000D2548 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890B24 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_E9B00.cpp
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

typedef struct { float v[4]; } __attribute__((aligned(16))) Vec;
typedef struct { char pad[1360]; void *object; } Unit;

typedef struct {
    char pad[16];
    Unit *unit;
    unsigned mode;
    Vec position, target;
    float f40, value;
} Action;
extern "C" void sub_D20B0(void *);
extern "C" void sub_D2548(void *, Vec *, float, float, Vec);

static inline void update(void *obj, Vec *target, float value, float t, Vec position)
{
    if (obj)
        sub_D2548(obj, target, value, t, position);
}

extern "C" void sub_E9B00(Action *a)
{
    switch (a->mode) {
    case 1:
        update(a->unit->object, &a->target, a->value, 0.0f, a->position);
        break;
    case 0:
    case 2:
    case 3:
        if (a->unit->object)
            sub_D20B0(a->unit->object);
        break;
    }
}
