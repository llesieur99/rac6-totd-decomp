/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_169550`
 * Address  : 0x00169550 (disc)
 * Extent   : 0x00169550 .. 0x00169678 (296 bytes, 74 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_169550.cpp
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

#include "action_query_e4d00.h"
typedef struct { unsigned long long value; unsigned extra; } Ref;
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) Vec;
struct Entry { char pad[48]; Vec pos; };
typedef struct {
    char gap[4]; Entry *node; char pad[8]; Unit *unit;
    char data[12]; Ref ref; char rest[40]; float radius;
} Action;
extern "C" Byte sub_11190(void *);

extern "C" Vec sub_13310(Ref *);
extern "C" int sub_169550(Action *a)
{
    char *h = (char *)a->unit + 600;
    bool valid = h && sub_11190(h);
    if (valid) {
        Vec v = sub_13310((Ref *)((char *)a->unit + 600));
        Vec *p = &a->node->pos;
        float x = v.x-p->x, y = v.y-p->y, z = v.z-p->z;
        if (x*x+y*y+z*z < a->radius*a->radius) {
            int id = a->unit->table->query(a->unit, 12);
            return sub_BEE48(a->unit, id, 1);
        }
    }
    return 0;
}
