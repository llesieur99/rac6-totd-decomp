/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls and eight branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_49890`
 * Address  : 0x00049890 (disc)
 * Extent   : 0x00049890 .. 0x00049B98 (776 bytes, 194 instructions)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * Callee   : `sub_11B70`, at 0x00011B70 (disc)
 * Callee   : `sub_13920`, at 0x00013920 (disc)
 * Callee   : `sub_13050`, at 0x00013050 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * Global   : `g_10723ACC`, at 0x10723ACC (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A044, 0x0088A048, 0x0088A050, 0x0088A0E4,
 *            0x0088A0E8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_49890.cpp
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
    struct Unit *unit;
    char pad_44[0x10];
    Model *model;
    int f_58;
    char pad_5c[0x08];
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
    char pad_18[0x28];
    Vec f_40;
    char pad_50[0xBC];
    float f_10c, f_110, f_114;
    int f_118;
};

struct Entry {
    char pad_0[0x30];
    Vec position;
    char pad_40[0x50];
};

struct Settings {
    char pad_0[0xCF4];
    float value;
};

struct Owner {
    char pad_0[0x14];
    Moby *moby;
    char pad_18[0x388];
    unsigned int from[3];
    unsigned int to[3];
    char pad_3b8[0xC8];
    char tickets[4];
};

extern "C" {
    extern EntryPool g_1064FC80;
    extern Entry *g_10723AC0;
    extern unsigned int g_10723ACC;

    extern void sub_14250(Moby *);
    extern void sub_13F70(Matrix *, const Matrix *, const void *);
    extern Moby *sub_11B70(int, int, const Vec *, const Axes *, float);
    extern void sub_13920(void *, Moby *, int);
    extern void sub_13050(Unit *, Vec, Vec);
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

static inline Entry *entry(int index)
{
    if (index != -1)
        return &g_10723AC0[index];
    return 0;
}

/* The larger and the smaller of two numbers, without a branch. */
static inline int larger(int a, int b)
{
    int d = a - b;
    return a - (d & (d >> 31));
}

static inline int smaller(int a, int b)
{
    int d = b - a;
    return a + (d & (d >> 31));
}

extern "C"
void sub_49890(Owner *self, float speed, float range, int part_idx, int a, int b)
{
    Moby *source = self->moby;
    Part *part = find_part(source->model->table, smaller(larger(part_idx, 3), 5));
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
    Moby *spawned = sub_11B70(16, 557, &pos, &axes, 1.0f);

    Unit *unit = spawned->unit;
    unit->moby->f_58 = self->moby->id;
    sub_13920(self->tickets, unit->moby, 0);
    unit->f_10c = speed;
    unit->f_110 = range;
    unit->f_118 = 1;
    unit->f_114 = 0.2f;
    unit->moby->scale = 6.0f;
    unit->f_40 = matrix.row2;

    if (a < g_10723ACC && b < g_10723ACC) {
        Entry *first = entry(a);
        Entry *second = entry(b);
        if (first && second)
            sub_13050(unit, first->position, second->position);
    }
}
