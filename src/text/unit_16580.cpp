/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_16580`
 * Address  : 0x00016580
 * Extent   : 0x00016580 .. 0x00016634 (180 bytes, 45 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_16580.cpp
 *
 * The source of the function is by cadelass, who wrote it from the
 * European build, BCES00052 v01.00, and matched it there.  Here it has the
 * disc's addresses.  The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Object;

struct ObjectTable {
    char pad_0[0x4C];
    Vec (*direction)(Object *);
};

struct Object {
    const ObjectTable *table;
    char pad_4[0x4C];
    float speed;
};

static inline Vec scale(const Vec &v, float s)
{
    Vec r;
    r.x = v.x * s;
    r.y = v.y * s;
    r.z = v.z * s;
    r.w = v.w * s;
    return r;
}

extern "C" Vec sub_16580(Object *self)
{
    return scale(self->table->direction(self), self->speed);
}
