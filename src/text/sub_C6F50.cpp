/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Places an attached object on one part of the model of the node its
 * handle names, composing the part's matrix with the node's own.  First,
 * when bit 0 of the two objects' flags differs, it calls `sub_10630` (set
 * only on the attached object) or `sub_116A0` (set only on the source) on
 * the attached object.  A handle that does not resolve goes to the virtual
 * `missing`.
 *
 * Three source forms matter to the instructions.  The moby's rows are not
 * of the local matrix's struct type (see `moby.h`).  The twelve floats of
 * the axes are read before any is written.  The test of a part is a
 * function of its own, which makes the compiler align the block after the
 * lookup.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C6F50`
 * Address  : 0x000C6F50
 * Extent   : 0x000C6F50 .. 0x000C7210 (704 bytes, 176 instructions)
 * Callee   : `sub_10630`, at 0x00010630 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * Callee   : `sub_13960`, at 0x00013960 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008902C8, 0x008902CC, 0x008902D0, 0x008902D4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_C6F50.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

#include "moby.h"
#include "node.h"

struct Attachment;
struct AttachmentTable {
    char pad_0[0x18];
    void (*missing)(Attachment *);
};
struct Attachment {
    AttachmentTable *table;
    char pad_4[0x10];
    Moby *moby;
    char pad_18[8];
    Handle handle;
    char pad_28[4];
    unsigned index;
};

extern "C" void sub_10630(Moby *, int);
extern "C" void sub_116A0(Moby *, int);
extern "C" void sub_13960(Moby *);

extern "C"
extern "C" void sub_C6F50(Attachment *attachment)
{
    Moby *source = reinterpret_cast<Moby *>(lookup(key_of(attachment->handle)));
    if (source) {
        if (!(source->flags & 1)) {
            if (attachment->moby->flags & 1)
                sub_10630(attachment->moby, 0);
        } else {
            if (!(attachment->moby->flags & 1))
                sub_116A0(attachment->moby, 0);
        }

        Part *part = find_part(source->model->table, attachment->index);
        sub_14250(source);

        /* The original reads the index even when the lookup returns null. */
        Matrix matrix = source->pose[part->index];
        float scale = source->scale;
        matrix.row3.x *= scale;
        matrix.row3.y *= scale;
        matrix.row3.z *= scale;
        source->transform.row0.w = 0.0f;
        source->transform.row1.w = 0.0f;
        source->transform.row2.w = 0.0f;
        source->transform.row3.w = 1.0f;
        sub_13F70(&matrix, &matrix, source);
        attachment->moby->transform.row3 = matrix.row3;
        set_axes(attachment->moby->transform, matrix);
        sub_13960(attachment->moby);
    } else {
        attachment->table->missing(attachment);
    }
}
