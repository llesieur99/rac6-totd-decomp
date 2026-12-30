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
 * Symbol   : `sub_231C48`
 * Address  : 0x00231C48
 * Extent   : 0x00231C48 .. 0x00231D90 (328 bytes, 82 instructions)
 * Symbol   : `sub_231D90`
 * Address  : 0x00231D90
 * Extent   : 0x00231D90 .. 0x00231E64 (212 bytes, 53 instructions)
 * Callee   : `sub_12DF0`, at 0x00012DF0 (disc)
 * Callee   : `sub_11480`, at 0x00011480 (disc)
 * Callee   : `sub_10900`, at 0x00010900 (disc)
 * Callee   : `sub_134C0`, at 0x000134C0 (disc)
 * Callee   : `sub_132E0`, at 0x000132E0 (disc)
 * Callee   : `sub_10650`, at 0x00010650 (disc)
 * Callee   : `sub_13700`, at 0x00013700 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008974BC, 0x008974C4, 0x008974C8, 0x008974CC,
 *            0x008974D0 (disc)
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
 * of the European disc, 540 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_231C48`: the height of what lies under the object, and its normal or the object's own axis.
 * * `sub_231D90`: sends the normal scaled by that height.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 2 functions differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (2 of its 2 functions differ).
 * * The level.  The result of `sub_10650` is written back to `height`,
 *   which nothing reads after: without that store `sub_231C48` does not
 *   match.  What the authors wrote there is not known.
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The extent.  The last 4 bytes of `sub_231C48` are a `nop` the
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

struct __attribute__((aligned(16))) Vec4 {
    float x, y, z, w;
};

static inline Vec4 make_vec4(float x, float y, float z, float w)
{
    Vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct Target {
    char pad_0[0x160];
    Vec4 normal;
};

struct Body {
    char pad_0[0x40];
    Target target;
    char pad_1b0[0x230];
    char f_3e0[0x10];
};

struct Frame {
    char pad_0[0x10];
    Vec4 up;
    Vec4 axis;
};

struct Object {
    char pad_0[4];
    Frame *frame;
    char pad_8[8];
    Body *body;
};

struct World {
    char pad_0[0x20D0];
    char f_20d0[0x10];
};

extern "C" {
unsigned int sub_12DF0(Body *);
void sub_11480(char *, unsigned int, int, float *, float *);
float sub_10900(float, float, int);
World *sub_134C0(Body *);
Vec4 sub_132E0(char *, const Vec4 *, float);
float sub_10650(float, float, float);
void sub_13700(Target *, int, Vec4 *);
float sub_231C48(Object *object, Vec4 *normal);
void sub_231D90(Object *object);
}

extern "C" float sub_231C48(Object *object, Vec4 *normal)
{
    float height;
    float depth;
    unsigned int id = sub_12DF0(object->body);
    sub_11480(object->body->f_3e0, id, 0, &height, &depth);
    depth = sub_10900(depth, 0.3f, 4);
    World *world = sub_134C0(object->body);
    Vec4 up = object->frame->up;
    Vec4 slope = sub_132E0(world->f_20d0, &up, depth);
    float level = sub_10650(height, 0.35f, 0.7f);
    height = level;
    if (level > 0.0f)
        *normal = slope;
    else
        *normal = object->frame->axis;
    return level * 4.0f;
}

extern "C" void sub_231D90(Object *object)
{
    Vec4 normal;
    Vec4 push;
    float scale = sub_231C48(object, &normal);
    Target *target = &object->body->target;
    push = make_vec4(scale * normal.x, scale * normal.y, scale * normal.z, scale * normal.w);
    target->normal = normal;
    sub_13700(target, 0x1D4, &push);
}
