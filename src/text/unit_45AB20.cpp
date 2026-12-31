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
 * Symbol   : `sub_45AB20`
 * Address  : 0x0045AB20
 * Extent   : 0x0045AB20 .. 0x0045AD28 (520 bytes, 130 instructions)
 * Symbol   : `sub_45AE50`
 * Address  : 0x0045AE50
 * Extent   : 0x0045AE50 .. 0x0045AF0C (188 bytes, 47 instructions)
 * Callee   : `sub_250178`, at 0x00250178 (disc)
 * Callee   : `sub_250BF8`, at 0x00250BF8 (disc)
 * Callee   : `sub_251218`, at 0x00251218 (disc)
 * Callee   : `sub_3B1C48`, at 0x003B1C48 (disc)
 * Callee   : `sub_44D810`, at 0x0044D810 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x008A5C94, 0x008A5CBC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -falign-labels=8
 *            -frename-registers -fno-strict-aliasing -fno-exceptions
 *            -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 708 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_45AB20`.  Transforms an indexed matrix and appends the created handle.
 * * `sub_45AE50`.  Processes three entries and initializes the remaining fields.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (2 of its 2 functions differ).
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

extern "C" {
struct Vec { float x, y, z, w; } __attribute__((aligned(16)));

struct Matrix { Vec x, y, z, position; };
struct Basis { Vec x, y, z; };
struct Entry { char pad[576]; int id; unsigned index; char end[8]; };
struct Table { Entry *entries; char pad[8]; unsigned char count; };
struct Data { char pad[16]; unsigned flags; char pad14[48]; Table *table; };
struct Object {
    Matrix matrix;
    char pad40[20];
    Data *data;
    char pad58[12];
    unsigned id;
    char pad68[48];
    Matrix *matrices;
    char pad9c[52];
    float scale;
};
struct Handle { unsigned long long value; };
struct Result { char pad[72]; Handle handle; char pad50[8]; unsigned id; };
struct State {
    char pad[20];
    Object *object;
    char pad18[280];
    int count;
    unsigned field134;
    Handle handles[4];
    unsigned total, a, b, field164;
    float c, d;
    unsigned field170;
    unsigned char flag;
};
void sub_251218(Object *);
void sub_250178(Matrix *, Matrix *, Object *);
Result *sub_250BF8(int, int, Vec *, Basis *, float);
void sub_3B1C48(State *);
void sub_44D810(unsigned *, int);

void sub_45AB20(State *p, unsigned index)
{
    Object *object = p->object;
    Table *table = object->data->table;
    Entry *entry = 0;
    if (index < table->count)
    {
        entry = &table->entries[index];
        if (entry->id == -1)
            entry = 0;
    }
    sub_251218(object);
    Matrix m = object->matrices[entry->index];
    float scale = object->scale;
    m.position.x *= scale;
    m.position.y *= scale;
    m.position.z *= scale;
    object->matrix.x.w = 0.0f;
    object->matrix.y.w = 0.0f;
    object->matrix.z.w = 0.0f;
    object->matrix.position.w = 1.0f;
    sub_250178(&m, &m, object);
    Basis basis;
    basis.x.x = m.x.x; basis.x.y = m.x.y; basis.x.z = m.x.z; basis.x.w = m.x.w;
    basis.y.x = m.y.x; basis.y.y = m.y.y; basis.y.z = m.y.z; basis.y.w = m.y.w;
    basis.z.x = m.z.x; basis.z.y = m.z.y; basis.z.z = m.z.z; basis.z.w = m.z.w;
    Vec position = m.position;
    Result *result = sub_250BF8(156, 1330, &position, &basis, 1.0f);
    result->id = p->object->id;
    p->handles[p->count] = result->handle;
    p->count++;
    p->total++;
}

void sub_45AE50(State *p)
{
    p->object->data->flags |= 2;
    sub_3B1C48(p);
    p->total = 0;
    sub_45AB20(p, 0);
    sub_45AB20(p, 1);
    sub_45AB20(p, 2);
    p->c = 1.0f;
    p->b = 0;
    p->a = 1;
    p->d = 5.0f;
    sub_44D810(&p->field170, 4);
    p->flag = 0;
}
}
