/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Functions of one source file: routines and the functions that call
 * them.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_44190`
 * Address  : 0x00044190
 * Extent   : 0x00044190 .. 0x000441C0 (48 bytes, 12 instructions)
 * Symbol   : `sub_4A320`
 * Address  : 0x0004A320
 * Extent   : 0x0004A320 .. 0x0004AA38 (1816 bytes, 454 instructions)
 * Symbol   : `sub_4AB28`
 * Address  : 0x0004AB28
 * Extent   : 0x0004AB28 .. 0x0004AB68 (64 bytes, 16 instructions)
 * Callee   : `sub_14250`, at 0x00014250 (disc)
 * Callee   : `sub_13F70`, at 0x00013F70 (disc)
 * Callee   : `sub_11B70`, at 0x00011B70 (disc)
 * Callee   : `sub_13920`, at 0x00013920 (disc)
 * Callee   : `sub_12B10`, at 0x00012B10 (disc)
 * Callee   : `sub_12210`, at 0x00012210 (disc)
 * Callee   : `sub_13A30`, at 0x00013A30 (disc)
 * Callee   : `sub_13980`, at 0x00013980 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * Global   : `g_10723ACC`, at 0x10723ACC (disc)
 * Global   : `g_10675410`, at 0x10675410 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A014, 0x0088A020, 0x0088A03C, 0x0088A044,
 *            0x0088A048, 0x0088A050, 0x0088A0E4, 0x0088A0E8,
 *            0x0088A0F4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 1928 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_44190`.  Tests the moby height plus 10 against a point.
 * * `sub_4A320`.  Spawns class 557 at a part of the owner and aims it.
 * * `sub_4AB28`.  Calls `sub_4A320` with an entry index as the only target.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 3 functions differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (3 of its 3 functions differ).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The extent.  The last 4 bytes of `sub_4A320` are a `nop` the
 *   compiler writes after its last return, inside the function's
 *   section.
 * * The file.  It holds the functions that show they share it; the
 *   game's file held others too, whose calls to these do not show it.
 * * The names.  Each `sub_` name is an alias: it says the place on the
 *   US disc where the function lies.
 *
 * Reopening condition
 * -------------------
 * The source matches the European disc. The gate has to be run on the
 * US disc before the bodies are proven there.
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
    int id;
    unsigned int flags;
    char pad_6c[0x2C];
    Matrix *pose;
    char pad_9c[0x34];
    float scale;
    char pad_d4[0xAC];
};

struct Unit {
    char pad_0[0x14];
    Moby *moby;
    char pad_18[0x28];
    Vec f_40;
    char pad_50[0xA0];
    Vec f_f0;
    char pad_100[0x0C];
    float f_10c, f_110, f_114;
    int f_118;
    char pad_11c[0x28];
    int f_144;
    char pad_148[5];
    unsigned char f_14d, f_14e;
};

struct Entry {
    char pad_0[0x30];
    Vec position;
    char pad_40[0x50];
};

struct Owner {
    char pad_0[0x14];
    Moby *moby;
    char pad_18[0x468];
    char tickets[4];
};

extern "C" {
    extern Entry *g_10723AC0;
    extern unsigned int g_10723ACC;
    extern Vec g_10675410;

    extern void sub_14250(Moby *);
    extern void sub_13F70(Matrix *, const Matrix *, const void *);
    extern Moby *sub_11B70(int, int, const Vec *, const Axes *, float);
    extern void sub_13920(void *, Moby *, int);
    extern void sub_12B10(Unit *, int);
    extern void sub_12210(Unit *);
    extern void sub_13A30(Unit *, float);
    extern void sub_13980(Unit *, Vec);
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

static inline Vec sub_vec(const Vec &a, const Vec &b)
{
    Vec r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    r.w = a.w - b.w;
    return r;
}

static inline Vec lerp_vec(const Vec &a, const Vec &b, float s)
{
    Vec r;
    r.x = (b.x - a.x) * s + a.x;
    r.y = (b.y - a.y) * s + a.y;
    r.z = (b.z - a.z) * s + a.z;
    r.w = (b.w - a.w) * s + a.w;
    return r;
}

extern "C" int sub_44190(Owner *self, Vec point)
{
    Moby *moby = self->moby;
    if ((moby->transform.row3.y + 10.0f) < point.y) {
        return 1;
    } else {
        return 0;
    }
}

extern "C"
void sub_4A320(Owner *self, Moby *from, int index, const Vec *at, float speed,
               float range, unsigned int part_idx, float time, bool chase,
               bool keep)
{
    Moby *source = self->moby;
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
    Moby *spawned = sub_11B70(16, 557, &pos, &axes, 1.0f);

    Unit *unit = spawned->unit;
    unit->moby->f_58 = self->moby->id;
    sub_13920(self->tickets, unit->moby, 0);
    unit->f_10c = speed;
    unit->f_110 = range;
    unit->f_118 = 1;
    unit->f_114 = 0.2f;
    unit->moby->scale = 6.0f;

    Vec dir = matrix.row2;
    Vec target = g_10675410;

    if (from) {
        if (!keep)
            dir = sub_vec(from->transform.row3, unit->moby->transform.row3);
        target = from->transform.row3;
        unit->f_144 = from->id;
    }

    if (index >= 0 && index < g_10723ACC) {
        Entry *e = entry(index);
        if (e) {
            sub_12B10(unit, index);
            dir = sub_vec(e->position, unit->moby->transform.row3);
            target = e->position;
        }
    }

    if (at) {
        unit->f_f0 = *at;
        unit->f_14d = 1;
        target = *at;
    }

    if (keep)
        sub_12210(unit);
    unit->f_40 = dir;
    sub_13A30(unit, time);

    if (chase) {
        unit->f_14e = 1;
        if (sub_44190(self, target)) {
            Moby *moby = unit->moby;
            Vec v = lerp_vec(moby->transform.row3, target, 0.2f);
            v.y = moby->transform.row3.y - (target.y - moby->transform.row3.y);
            sub_13980(unit, v);
        } else {
            Moby *moby = unit->moby;
            Vec v = lerp_vec(moby->transform.row3, target, 0.4f);
            v.y = (target.y - moby->transform.row3.y) * 0.0f + moby->transform.row3.y;
            sub_13980(unit, v);
        }
    }
}

extern "C" void sub_4AB28(Owner *self, int index, float speed, float range,
                          unsigned int part_idx)
{
    sub_4A320(self, 0, index, 0, speed, range, part_idx, 0.0f, false, false);
}
