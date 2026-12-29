/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of seven calls and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Address  : 0x000E5008 (disc)
 * Extent   : 0x000E5008 .. 0x000E51A0 (408 bytes, 102 instructions)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_CFB48`, at 0x000CFB48 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008909F8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing
 *
 *     python tools/verify_bodies.py --disc-only sub_E5008.c
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 *
 * The file is in C, though the game's own files are C++ where this
 * function lies: the same statements in C++ give other bytes, and no C++
 * form that gives the disc's is known (docs/COMPILER.md, the language of
 * the game's files).
 */

#include "vec4.h"
typedef struct Owner Owner;
typedef struct { char pad[88]; int (*select)(Owner *, int); } Table;
struct Owner { Table *table; char pad4[596]; unsigned long long handle; };
typedef struct { char pad[48]; Vec4 position; } Node;
typedef struct { char pad[4]; Node *node; char pad8[8]; Owner *owner; char pad14[12]; char probe[1]; } State;
extern Vec4 sub_13310(unsigned long long *);
extern unsigned char sub_11190(unsigned long long *);
extern unsigned char sub_CFB48(char *);
extern _Bool sub_BEE48(Owner *, int, int);

static inline float distance_sq(const Vec4 *a, Vec4 b)
{
    float x = a->x - b.x;
    float y = a->y - b.y;
    float z = a->z - b.z;
    return x * x + y * y + z * z;
}

static inline _Bool activate(State *s, int id)
{
    int action = s->owner->table->select(s->owner, id);
    return sub_BEE48(s->owner, action, 1);
}

static inline _Bool moving(unsigned long long *h)
{
    return h && sub_11190(h);
}

int sub_E5008(State *s)
{
    Vec4 target = sub_13310(&s->owner->handle);
    if (distance_sq(&s->node->position, target) < 9.0f && activate(s, 8))
        return 1;
    if (!sub_CFB48(s->probe))
        return 0;
    if (moving(&s->owner->handle))
        return activate(s, 8);
    return activate(s, 7);
}
