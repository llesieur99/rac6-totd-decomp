/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_D2AF0`
 * Address  : 0x000D2AF0 (disc)
 * Extent   : 0x000D2AF0 .. 0x000D2C3C (332 bytes, 83 instructions)
 * Callee   : `sub_126A0`, at 0x000126A0 (disc)
 * Callee   : `sub_13BD0`, at 0x00013BD0 (disc)
 * Callee   : `sub_131D0`, at 0x000131D0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_D2AF0.cpp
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

#include "vec4.h"

typedef struct Object Object;
typedef struct {
    char pad[12];
    void (*start)(Object *);
    void (*get)(Object *);
} Table;
struct Object {
    Table *table;
    char pad[76];
    Vec4 position;
    char pad60[448];
    Vec4 field220;
};
extern "C" void sub_126A0(Object *, int, Vec4 *);
extern "C" void *sub_13BD0(void);
extern "C" void sub_131D0(void *, Object *);

static inline Vec4 add(const Vec4 *a, const Vec4 *b)
{
    Vec4 r;
    r.x = a->x+b->x;
    r.y = a->y+b->y;
    r.z = a->z+b->z;
    r.w = a->w+b->w;
    return r;
}

extern "C" void sub_D2AF0(Object *self, const Vec4 *offset, const Vec4 *value)
{
    self->field220 = *value;
    self->table->start(self);
    Vec4 *pos = &self->position;
    Vec4 sum = add(pos, offset);
    sub_126A0(self, 468, &sum);
    self->table->get(self);
    sub_131D0(sub_13BD0(), self);
}
