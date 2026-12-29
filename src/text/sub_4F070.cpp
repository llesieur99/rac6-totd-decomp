/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_4F070`
 * Address  : 0x0004F070 (disc)
 * Extent   : 0x0004F070 .. 0x0004F340 (720 bytes, 180 instructions)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * Callee   : `sub_11B70`, at 0x00011B70 (disc)
 * Callee   : `sub_13540`, at 0x00013540 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_101AFF10`, at 0x101AFF10 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A144, 0x0088A148, 0x0088A15C, 0x0088A160 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_4F070.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct __attribute__((aligned(16))) Vec { float x, y, z, w; };
struct Matrix { Vec row0, row1, row2, row3; };
struct Axes { Vec row0, row1, row2; };
struct Transform { Vec row0, row1, row2, row3; };

struct Part {
    char pad_0[0x240];
    int f_240, index;
    char pad_248[8];
};

struct Table {
    Part *parts;
    char pad_4[8];
    unsigned char count;
};

struct Model {
    char pad_0[0x44];
    Table *table;
};

struct Moby {
    Transform transform;
    void *unit;
    char pad_44[0x10];
    Model *model;
    char pad_58[0x0C];
    unsigned int id;
    unsigned int flags;
    char pad_6c[0x2C];
    Matrix *pose;
    char pad_9c[0x34];
    float scale;
    char pad_d4[0xAC];
};

struct EntryPool {
    Moby *entries;
    char pad_4[12];
    unsigned int last;
};

struct Unit {
    char pad_0[0x14];
    Moby *moby;
    char pad_18[0x72C];
    unsigned int target;
};

extern "C" {
    extern EntryPool g_1064FC80;
    extern int g_101AFF10;

    extern void sub_14250(Moby *);
    extern void sub_13F70(Matrix *, const Matrix *, const void *);
    extern Moby *sub_11B70(int, int, const Vec *, const Axes *, float);
    extern void sub_13540(void *, Vec, Vec, Moby *, Moby *);
}

static inline Moby *lookup(unsigned int id)
{
    unsigned int index = id & 0xFFFF;
    if (index <= g_1064FC80.last) {
        Moby *e = &g_1064FC80.entries[index];
        unsigned int v = e->id;
        int diff = (int)((v - id) | (id - v)) >> 31;
        return (Moby *)((unsigned int)e & ~diff);
    }
    return 0;
}

static inline bool part_used(const Table *table, unsigned int index)
{
    return table->parts[index].f_240 != -1;
}

static inline Part *find_part(const Table *table, unsigned int index)
{
    if (index < table->count && part_used(table, index))
        return &table->parts[index];
    return 0;
}

static inline void set_axes(Axes &axes, const Matrix &matrix)
{
    float x0 = matrix.row0.x, y0 = matrix.row0.y;
    float z0 = matrix.row0.z, w0 = matrix.row0.w;
    float x1 = matrix.row1.x, y1 = matrix.row1.y;
    float z1 = matrix.row1.z, w1 = matrix.row1.w;
    float x2 = matrix.row2.x, y2 = matrix.row2.y;
    float z2 = matrix.row2.z, w2 = matrix.row2.w;

    axes.row0.x = x0;
    axes.row0.y = y0;
    axes.row0.z = z0;
    axes.row0.w = w0;
    axes.row1.x = x1;
    axes.row1.y = y1;
    axes.row1.z = z1;
    axes.row1.w = w1;
    axes.row2.x = x2;
    axes.row2.y = y2;
    axes.row2.z = z2;
    axes.row2.w = w2;
}

static inline Vec fmadd_vec(const Vec &a, float s, const Vec &b)
{
    Vec r;
    r.x = a.x * s + b.x;
    r.y = a.y * s + b.y;
    r.z = a.z * s + b.z;
    r.w = a.w * s + b.w;
    return r;
}

extern "C"
void sub_4F070(Unit *self, unsigned int part_idx)
{
    Moby *source = lookup(self->target);
    Part *part = find_part(source->model->table, part_idx);
    sub_14250(source);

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

    Axes axes;
    set_axes(axes, matrix);
    Vec pos = matrix.row3;
    Moby *spawned = sub_11B70(162, 1359, &pos, &axes, 1.0f);

    Moby *m = self->moby;
    const Vec &fwd = m->transform.row1;
    const Vec &mpos = m->transform.row3;
    Vec target = fmadd_vec(fwd, 5.0f, mpos);
    sub_13540(spawned->unit, fwd, target, m, source);
    g_101AFF10++;
}
