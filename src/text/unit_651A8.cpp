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
 * Symbol   : `sub_651A8`
 * Address  : 0x000651A8
 * Extent   : 0x000651A8 .. 0x000655F0 (1096 bytes, 274 instructions)
 * Symbol   : `sub_655F0`
 * Address  : 0x000655F0
 * Extent   : 0x000655F0 .. 0x00065624 (52 bytes, 13 instructions)
 * Callee   : `sub_14180`, at 0x00014180 (disc)
 * Callee   : `sub_13D30`, at 0x00013D30 (disc)
 * Callee   : `sub_11D70`, at 0x00011D70 (disc)
 * Callee   : `sub_13F50`, at 0x00013F50 (disc)
 * Callee   : `sub_12000`, at 0x00012000 (disc)
 * Callee   : `sub_67820`, at 0x00067820 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A818, 0x0088A824, 0x0088A828, 0x0088A82C,
 *            0x0088A830, 0x0088A834, 0x0088A838, 0x0088A83C,
 *            0x0088A840, 0x0088A844, 0x0088A848, 0x0088A84C (disc)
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
 * of the European disc, 1148 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_651A8`: makes six to nine calls of `sub_12000` with a random point
 *   and velocity around the actor's node.
 * * `sub_655F0`: calls `sub_67820`, then `sub_651A8`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 2 functions differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (2 of its 2 functions differ).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The extent.  The last 4 bytes of `sub_651A8` are a `nop` the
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

typedef struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

struct Shape;
struct ShapeData;
struct ShapePart;

struct Node {
    char pad0[0x10];
    Vec4 f_10;
    char pad20[0x10];
    Vec4 position;
    char pad40[0x88];
    Shape *shape;
};

struct Actor {
    char pad0[0x14];
    Node *node;
};

extern unsigned g_106755B0;

extern "C" ShapeData *sub_14180(Shape *);
extern "C" ShapePart *sub_13D30(ShapeData *, int);
extern "C" const Vec4 *sub_11D70(ShapePart *);
extern "C" void sub_13F50(float *, float *, float);
extern "C" void sub_12000(Vec4, Vec4, float, float);
extern "C" void sub_67820(Actor *);

static inline unsigned next(void)
{
    unsigned v = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = v >> 1;
    return v;
}

static inline float random_unit(void)
{
    return (next() >> 8) * 5.9604645e-08f;
}

static inline Vec4 offset(const Vec4 *p, float x, float y, float z)
{
    Vec4 out;
    out.x = p->x + x;
    out.y = p->y + y;
    out.z = p->z + z;
    out.w = p->w + 0.0f;
    return out;
}

static inline Vec4 add_scaled(const Vec4 *p, Vec4 d, float k)
{
    Vec4 out;
    out.x = p->x + k*d.x;
    out.y = p->y + k*d.y;
    out.z = p->z + k*d.z;
    out.w = p->w + k*d.w;
    return out;
}

static inline Vec4 scale(Vec4 v, float k)
{
    Vec4 out;
    out.x = k*v.x;
    out.y = k*v.y;
    out.z = k*v.z;
    out.w = k*v.w;
    return out;
}

extern "C" void sub_651A8(Actor *a)
{
    for (unsigned n = ((next() >> 1) & 3) + 6; n; n--) {
        Vec4 v;
        v.x = 0.0f;
        v.y = 0.0f;
        v.z = 0.0f;
        v.w = 0.0f;
        if (a->node->shape && sub_14180(a->node->shape))
            v = *sub_11D70(sub_13D30(sub_14180(a->node->shape), 0));
        Vec4 velocity = scale(v, -0.4f);
        float length = random_unit() * 0.45f + 0.0f;
        long long angle = (int)((next() >> 1) & 4095) - 2048;
        float elevation = random_unit();
        float s, c, t, u;
        sub_13F50(&s, &c, angle * 3.14159274f * 0.00048828125f);
        sub_13F50(&t, &u, elevation * 3.14159274f - 1.57079637f);
        float x = length * (u * s), y = length * t, z = length * (u * c);
        Vec4 point = add_scaled(&a->node->position, a->node->f_10, 0.5f);
        sub_12000(offset(&point, x, y, z), offset(&velocity, x, y, z),
                  8.0f, 1.0f);
    }
}

extern "C" void sub_655F0(Actor *a)
{
    sub_67820(a);
    sub_651A8(a);
}
