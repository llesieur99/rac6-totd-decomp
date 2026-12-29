/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls and four branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_574E8`
 * Address  : 0x000574E8 (disc)
 * Extent   : 0x000574E8 .. 0x00057680 (408 bytes, 102 instructions)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * Callee   : `sub_56280`, at 0x00056280 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A2C0 (disc)
 * Slot     : 0x0088A2C4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_574E8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "moby.h"

struct Item {
    char pad_0[0x40];
    void *f_40;
    char pad_44[0x20];
    unsigned int key;
    char pad_68[0x118];
};

struct Items {
    Item *items;
    char pad_4[0xC];
    unsigned int limit;
};

struct Holder {
    char pad_0[0x14];
    Moby *moby;
    char pad_18[0x494];
    unsigned int target;
};

extern "C" Items g_1064FC80[];
extern "C" void sub_56280(void *);

static inline Item *find_item(unsigned int key)
{
    unsigned int index = key & 0xFFFF;
    if (index > g_1064FC80->limit)
        return 0;
    Item *item = g_1064FC80->items + index;
    return (Item *)((unsigned int)item
            & ~((int)((item->key - key) | (key - item->key)) >> 31));
}

extern "C"
extern "C" void sub_574E8(Holder *self)
{
    Moby *m = self->moby;
    Part *part = find_part(m->model->table, 0);
    sub_14250(m);
    Matrix matrix = m->pose[part->index];
    float scale = m->scale;
    matrix.row3.x *= scale;
    matrix.row3.y *= scale;
    matrix.row3.z *= scale;
    m->transform.row0.w = 0.0f;
    m->transform.row1.w = 0.0f;
    m->transform.row2.w = 0.0f;
    m->transform.row3.w = 1.0f;
    sub_13F70(&matrix, &matrix, m);
    Item *item = find_item(self->target);
    if (item)
        sub_56280(item->f_40);
}
