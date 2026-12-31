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
 * Symbol   : `sub_15D450`
 * Address  : 0x0015D450
 * Extent   : 0x0015D450 .. 0x0015D5D0 (384 bytes, 96 instructions)
 * Callee   : `sub_12C00`, at 0x00012C00 (disc)
 * Callee   : `sub_107C0`, at 0x000107C0 (disc)
 * Callee   : `sub_11770`, at 0x00011770 (disc)
 * Callee   : `sub_12730`, at 0x00012730 (disc)
 * Callee   : `sub_D2AF0`, at 0x000D2AF0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892A08, 0x00892A0C (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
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
 * of the European disc, 384 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_15D450`.  Advances an object along its path, then moves the unit's
 *   attached object by the offset from the leader to the new point.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 1 function differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (1 of its 1 function differs).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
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

struct Path;
struct Object;
struct Clock { char pad_0[0xA4]; float step; };
struct Leader { char pad_0[0x20]; Vec turn; Vec pos; };
struct Unit { char pad_0[0x550]; Object *attached; };

struct Action {
    char pad_0[4];
    Leader *leader;
    char pad_8[8];
    Unit *unit;
    char pad_14[0x14];
    float rate;
    float f_2c;
    float f_30;
    float velocity;
    char pad_38[0xC];
    Path *path;
    float along;
};

extern "C" {
extern Clock g_10731D00;
float sub_12C00(Path *, float, int);
float sub_107C0(float, float, float *, float, float, float, float);
float sub_11770(Path *, float, float, int, int);
Vec sub_12730(Path *, float, int);
void sub_D2AF0(Object *, const Vec *, const Vec *);
}

static inline Vec subtract(const Vec &a, const Vec &b)
{
    Vec d = { a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w };
    return d;
}

extern "C" void sub_15D450(Action *a)
{
    float left = sub_12C00(a->path, a->along, 0);
    float step = sub_107C0(0.0f, left, &a->velocity, a->rate, a->f_2c, a->f_30, g_10731D00.step);
    a->along = sub_11770(a->path, a->along, step, 0, 0);
    Vec at = sub_12730(a->path, a->along, 0);
    Vec turn, d;
    Unit *u = a->unit;
    d = subtract(at, a->leader->pos);
    turn = a->leader->turn;
    if (u->attached)
        sub_D2AF0(u->attached, &d, &turn);
}
