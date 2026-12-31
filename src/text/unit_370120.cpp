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
 * Symbol   : `sub_370120`
 * Address  : 0x00370120
 * Extent   : 0x00370120 .. 0x003703C0 (672 bytes, 168 instructions)
 * Symbol   : `sub_3703C0`
 * Address  : 0x003703C0
 * Extent   : 0x003703C0 .. 0x003703C4 (4 bytes, 1 instruction)
 * Callee   : `sub_4F7428`, at 0x004F7428 (disc)
 * Callee   : `sub_4F5BF8`, at 0x004F5BF8 (disc)
 * Callee   : `sub_24F858`, at 0x0024F858 (disc)
 * Callee   : `sub_250918`, at 0x00250918 (disc)
 * Callee   : `sub_4F7FE8`, at 0x004F7FE8 (disc)
 * Callee   : `sub_2513B8`, at 0x002513B8 (disc)
 * Callee   : `sub_4F51A0`, at 0x004F51A0 (disc)
 * Callee   : `sub_4FA280`, at 0x004FA280 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x008A1C1C, 0x008A1C20, 0x008A1C28, 0x008A1C2C,
 *            0x008A1C40, 0x008A1C44, 0x008A1C48, 0x008A1C54,
 *            0x008A1C58, 0x008A1C60, 0x008A1CBC, 0x008A1CC0,
 *            0x008A1D1C, 0x008A1D20, 0x008A1D24, 0x008A1D28 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_1064F648`, at 0x1064F648 (disc)
 * Global   : `g_10724BD8`, at 0x10724BD8 (disc)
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
 * of the European disc, 676 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_370120`. Updates an angle and draws two entries with a varying color and scale.
 * * `sub_3703C0`. Tail-calls sub_370120 with the same object.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 2 functions differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (1 of its 2 functions differs).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The extent.  The last 4 bytes of `sub_370120` are a `nop` the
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

struct Object {
    char pad[0x3b8];
    unsigned long long packed;
    char pad_3c0[0x30];
    char position[0x9c];
    float angle;
};
struct Entry {
    char pad[0x64];
    unsigned handle;
    char pad_68[0x118];
};
struct Table {
    Entry *entries;
    char pad[12];
    unsigned last;
};
struct Context {
    char pad[8];
    unsigned *current;
};
struct State {
    char pad[0xa4];
    float f_a4;
};
extern "C" {
extern State g_10731D00;
extern unsigned long long g_10027BE0, g_10027BC0;
extern Table g_1064FC80;
extern Context *g_1064F648;
extern void *g_10724BD8;
void sub_4F7428(void);
void sub_4F5BF8(int);
float sub_24F858(float, float, float, float);
float sub_250918(float);
void sub_4F7FE8(unsigned);
void *sub_2513B8(void *, int);
void sub_4F51A0(void *);
void sub_4FA280(void *, float, float, float);
}

static inline Entry *findEntry(unsigned h)
{
    unsigned index = h & 0xffff;
    if (index > g_1064FC80.last)
        return 0;
    Entry *entry = g_1064FC80.entries + index;
    return (Entry *)((unsigned)entry & ~((int)((entry->handle - h) | (h - entry->handle)) >> 31));
}

static inline void emit(Context *context, unsigned command, unsigned value)
{
    context->current[0] = command;
    context->current[1] = value;
    context->current += 2;
}

static inline unsigned maximum(unsigned a, unsigned b)
{
    long long difference = (long long)a - b;
    return a - (difference & (difference >> 63));
}

extern "C" void sub_370120(Object *object)
{
    sub_4F7428();
    sub_4F5BF8(8);
    object->angle = sub_24F858(object->angle, object->angle + 3.1415927f, -1.0f, g_10731D00.f_a4);
    while (object->angle > 6.2831855f)
        object->angle -= 6.2831855f;

    Entry *entry = findEntry((object->packed & g_10027BE0) >> g_10027BC0);
    int color = -256;
    if (entry)
        color = -16777216;
    float pulse = __builtin_fabsf(sub_250918(object->angle * 0.5f));
    unsigned intensity = (unsigned)(pulse * 255.0f);
    sub_4F7FE8(color | maximum(intensity, 128));

    emit(g_1064F648, 0x40a74, 0);
    emit(g_1064F648, 0x40a70, 0);
    sub_4F51A0(sub_2513B8(g_10724BD8, 203));
    float scale = (pulse * 0.25f + 1.0f) * 0.2f;
    sub_4FA280(object->position, 0.0f, scale, scale);
    sub_4F51A0(sub_2513B8(g_10724BD8, 202));
    sub_4FA280(object->position, -object->angle, 0.1f, 0.1f);
    emit(g_1064F648, 0x40a74, 1);
    emit(g_1064F648, 0x40a70, 1);
}

extern "C" void sub_3703C0(Object *object)
{
    sub_370120(object);
}
