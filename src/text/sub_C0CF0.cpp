/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The handle test and update both read the pair at offset 0x210.
 * The two vectors are snapshots taken before the virtual call at
 * slot 0x9C. A nonnegative index replaces only the position, using
 * the model and pose of the entry read again after that call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C0CF0`
 * Address  : 0x000C0CF0
 * Extent   : 0x000C0CF0 .. 0x000C0ED8 (488 bytes, 122 instructions)
 * Callee   : `sub_138F0`, at 0x000138F0 (disc)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * Callee   : `sub_10E30`, at 0x00010E30 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890148 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_C0CF0.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "moby.h"

struct AttachmentHandle {
    unsigned short key;
    short index;
};

extern "C" bool sub_138F0(const AttachmentHandle &);
extern "C" void sub_10E30(const AttachmentHandle &, Vec *, Vec *);

struct ActorC;
struct ActorCTable {
    char pad_0[0x9c];
    int (*part_index)(ActorC *);
};

struct ActorC {
    const ActorCTable *table;
    char pad_4[0x10];
    Moby *moby;
    char pad_18[0x1f8];
    AttachmentHandle attachment;

    bool has_attachment() const { return sub_138F0(attachment); }
};

static inline void part_position(Vec &position, Moby *m, int index)
{
    Table *table = m->model->table;
    Part *part = GET_PART(table, index);
    sub_14250(m);

    /* The original reads the index even when the lookup returns null. */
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

    position.x = matrix.row3.x;
    position.y = matrix.row3.y;
    position.z = matrix.row3.z;
    position.w = matrix.row3.w;
}

extern "C"
extern "C" void sub_C0CF0(ActorC *actor)
{
    if (!actor->has_attachment())
        return;

    Vec axis = actor->moby->axis1();
    Vec position = actor->moby->position();
    int index = actor->table->part_index(actor);
    if (index >= 0)
        part_position(position, actor->moby, index);
    sub_10E30(actor->attachment, &position, &axis);
}
