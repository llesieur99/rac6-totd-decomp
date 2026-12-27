/*
 * Target   : EU (BCES00052)
 * Address  : 0x00169520 (disc)
 * Extent   : 0x00169520 .. 0x00169648 (296 bytes, 74 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
#include "action_query_e4d00.h"
typedef struct { unsigned long long value; unsigned extra; } Ref;
typedef struct { float x,y,z,w; } __attribute__((aligned(16))) Vec;
struct Entry { char pad[48]; Vec pos; };
typedef struct {
    char gap[4]; Entry *node; char pad[8]; Unit *unit;
    char data[12]; Ref ref; char rest[40]; float radius;
} Action;
extern Byte sub_11190(void *);

extern Vec sub_13310(Ref *);
int sub_169520(Action *a)
{
    char *h = (char *)a->unit + 600;
    _Bool valid = h && sub_11190(h);
    if (valid) {
        Vec v = sub_13310((Ref *)((char *)a->unit + 600));
        Vec *p = &a->node->pos;
        float x = v.x-p->x, y = v.y-p->y, z = v.z-p->z;
        if (x*x+y*y+z*z < a->radius*a->radius) {
            int id = a->unit->table->query(a->unit, 12);
            return sub_BEE18(a->unit, id, 1);
        }
    }
    return 0;
}
