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
 * Symbol   : `sub_2433D0`
 * Address  : 0x002433D0
 * Extent   : 0x002433D0 .. 0x002435CC (508 bytes, 127 instructions)
 * Symbol   : `sub_243AB8`
 * Address  : 0x00243AB8
 * Extent   : 0x00243AB8 .. 0x00243B5C (164 bytes, 41 instructions)
 * Callee   : `sub_134C0`, at 0x000134C0 (disc)
 * Callee   : `sub_68428`, at 0x00068428 (disc)
 * Callee   : `sub_12DF0`, at 0x00012DF0 (disc)
 * Callee   : `sub_11570`, at 0x00011570 (disc)
 * Callee   : `sub_13D50`, at 0x00013D50 (disc)
 * Callee   : `sub_244670`, at 0x00244670 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00897C6C (disc)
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
 * of the European disc, 672 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_2433D0` copies the frame of the object's source into the object
 *   found for it, with a point one unit along y, and fills its record.
 * * `sub_243AB8` calls `sub_13D50` and `sub_244670` for that object, then
 *   `sub_2433D0`.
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
 * * A return type.  The return of `sub_134C0` is read as `int` and cast
 *   to the object: with a pointer return the code is other bytes. The
 *   type is an inference.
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

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    Vec4 v;
    v.x = a.x + b.x;
    v.y = a.y + b.y;
    v.z = a.z + b.z;
    v.w = a.w + b.w;
    return v;
}

struct Basis {
    vector float x, y, z;
};

struct Source {
    Basis basis;
    Vec4 pos;
    char pad_40[0x24];
    unsigned int f_64;
    char pad_68[8];
    Vec4 f_70;
};

struct Object {
    char pad_0[0x14];
    Source *source;
};

struct World {
    Basis basis;
    Vec4 pos;
    char pad_40[0x30];
    Vec4 f_70;
    Vec4 f_80;
    Vec4 f_90;
    Vec4 f_a0;
    unsigned int f_b0;
};

struct Record {
    char pad_0[0x50];
    unsigned int f_50;
    int f_54;
    float f_58;
};


struct Iface {
    struct Table {
        char pad_0[0x20];
        int (*f_20)(Iface *);
    } *table;
};

extern "C" {
int sub_134C0(Object *);
Record *sub_68428(World *);
unsigned int sub_12DF0(Object *);
Iface *sub_11570(void);
void sub_13D50(World *, int, int, float, int);
void sub_244670(float);
void sub_2433D0(Object *);
void sub_243AB8(Object *);
}

extern "C" void sub_2433D0(Object *object)
{
    int found = sub_134C0(object);
    Record *record = sub_68428((World *)found);
    World *world = (World *)found;
    world->f_b0 = object->source->f_64;
    world->basis = object->source->basis;
    world->f_80 = object->source->f_70;
    world->f_a0 = make_vec4(0.0f, 1.0f, 0.0f, 0.0f);
    world->pos = object->source->pos;
    world->f_90 = world->pos + make_vec4(0.0f, 1.0f, 0.0f, 0.0f);
    world->f_70 = make_vec4(0.0f, 0.0f, 0.0f, 0.0f);
    record->f_50 = sub_12DF0(object);
    record->f_54 = -1;
    record->f_58 = 0.0f;
}

extern "C" void sub_243AB8(Object *object)
{
    World *world = (World *)sub_134C0(object);
    Iface *iface = sub_11570();
    int id = iface->table->f_20(iface);
    sub_13D50(world, id, 0, 1.0f, 0);
    sub_244670(1.0f);
    sub_2433D0(object);
}
