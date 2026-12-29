/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_BE530`: a routine of six calls and eight branches.
 * * `sub_C0CF0`: a routine of five calls and four branches.
 * * `sub_C0ED8`: a routine of eight calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_BE530`
 * Address  : 0x000BE530 (disc)
 * Extent   : 0x000BE530 .. 0x000BE7E8 (696 bytes, 174 instructions)
 * Symbol   : `sub_C0CF0`
 * Address  : 0x000C0CF0 (disc)
 * Extent   : 0x000C0CF0 .. 0x000C0ED8 (488 bytes, 122 instructions)
 * Symbol   : `sub_C0ED8`
 * Address  : 0x000C0ED8 (disc)
 * Extent   : 0x000C0ED8 .. 0x000C1028 (336 bytes, 84 instructions)
 * Callee   : `sub_10550`, at 0x00010550 (disc)
 * Callee   : `sub_10E30`, at 0x00010E30 (disc)
 * Callee   : `sub_11400`, at 0x00011400 (disc)
 * Callee   : `sub_11C50`, at 0x00011C50 (disc)
 * Callee   : `sub_12820`, at 0x00012820 (disc)
 * Callee   : `sub_12AF0`, at 0x00012AF0 (disc)
 * Callee   : `sub_138F0`, at 0x000138F0 (disc)
 * Callee   : `sub_13D60`, at 0x00013D60 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890148, 0x00890168, 0x0089016C, 0x00890170,
 *            0x008901B8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_BE530.cpp
 *
 * The source of `sub_BE530`, `sub_C0CF0` and `sub_C0ED8` is by cadelass,
 * who wrote it from the European build, BCES00052 v01.00, and matched it
 * there.  Here it has the disc's addresses, and callers and callees stand
 * in one file and share their types.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "moby.h"

struct AttachmentHandle {
    unsigned short key;
    short index;
};

struct Attachment;

extern "C" {
bool sub_138F0(const AttachmentHandle &);
void sub_10E30(const AttachmentHandle &, Vec *, Vec *);
unsigned int sub_11C50(int);
void sub_12820(Matrix *, const Matrix *);
void sub_13D60(Matrix *, Moby *, Part *, Table *, int, unsigned int);
void sub_12AF0(char *link, Moby *);
Attachment *sub_10550(char *shared);
void sub_11400(Attachment *, float);
}
struct AttachmentTable {
    char pad_0[0x18];
    void (*update)(Attachment *);
    void (*reset)(Attachment *);
};
struct Attachment {
    const AttachmentTable *table;
};

struct ActorC;
struct ActorCTable {
    char pad_0[0x9C];
    int (*part_index)(ActorC *);
};
struct ActorC {
    const ActorCTable *table;
    char pad_4[0x10];
    Moby *moby;
    char pad_18[0x3C];
    char shared[0x1BC];
    AttachmentHandle attachment;
    char link[0x338];
    Attachment *dependent;
    char pad_550[0x6D];
    bool initialized;

    bool has_attachment() const { return sub_138F0(attachment); }
};

struct Settings {
    char pad_0[0x86FB];
    unsigned char mode;
    char pad_86fc[0xC];
    unsigned int frame;
};

struct Clock {
    char pad_0[0xA4];
    float step;
};

extern Settings g_101EFB20;
extern Clock g_10731D00;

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

extern "C" void sub_BE530(ActorC *actor, int index)
{
    unsigned int frame = g_101EFB20.frame;
    unsigned int limit = sub_11C50(3);
    unsigned char mode = g_101EFB20.mode;
    if (frame < limit || mode == 0 || index < 0)
        return;
    float scale = mode == 2 ? 0.5f : 2.5f;

    Moby *m = actor->moby;
    Table *table = m->model->table;
    Part *part = GET_PART(table, index);
    sub_14250(m);
    /* Both lookups use the index unconditionally, even after a miss. */
    Matrix *source = &m->pose[part->index];
    float s = m->scale;
    Matrix world, inverse, local;
    {
        Matrix t = *source;

        m = actor->moby;
        table = m->model->table;
        part = GET_PART(table, index);

        t.row3.x *= s;
        t.row3.y *= s;
        t.row3.z *= s;
        t.row0.x *= scale;
        t.row0.y *= scale;
        t.row0.z *= scale;
        t.row1.x *= scale;
        t.row1.y *= scale;
        t.row1.z *= scale;
        t.row2.x *= scale;
        t.row2.y *= scale;
        t.row2.z *= scale;
        world = t;
        world.row0.w = world.row1.w = world.row2.w = 0.0f;
        world.row3.w = 1.0f;
    }
    s = 1.0f / m->scale;
    world.row3.x *= s;
    world.row3.y *= s;
    world.row3.z *= s;
    sub_14250(m);
    {
        Matrix *d = &m->pose[part->index];
        d->row0.w = 0.0f;
        d->row1.w = 0.0f;
        d->row2.w = 0.0f;
        d->row3.w = 1.0f;
    }
    sub_12820(&inverse, &m->pose[part->index]);
    sub_13F70(&local, &inverse, &world);
    local.row0.w = 0.0f;
    local.row1.w = 0.0f;
    local.row2.w = 0.0f;
    local.row3.w = 1.0f;
    sub_13D60(&local, m, part, table, 1, -1);
}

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

extern "C" void sub_C0ED8(ActorC *actor)
{
    if (!actor->initialized) {
        if (actor->dependent)
            actor->dependent->table->reset(actor->dependent);
        sub_12AF0(actor->link, actor->moby);
        Attachment *attachment = sub_10550(actor->shared);
        attachment->table->update(attachment);
        float step = g_10731D00.step;
        sub_11400(sub_10550(actor->shared), step);
        sub_C0CF0(actor);
        sub_BE530(actor, actor->table->part_index(actor));
    }
}
