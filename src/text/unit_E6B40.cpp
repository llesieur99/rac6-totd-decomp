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
 * Symbol   : `sub_E6B40`
 * Address  : 0x000E6B40
 * Extent   : 0x000E6B40 .. 0x000E6CC0 (384 bytes, 96 instructions)
 * Symbol   : `sub_E6CC0`
 * Address  : 0x000E6CC0
 * Extent   : 0x000E6CC0 .. 0x000E6CE4 (36 bytes, 9 instructions)
 * Callee   : `sub_11A50`, at 0x00011A50 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_C6DE0`, at 0x000C6DE0 (disc)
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
 * of the European disc, 420 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_E6B40`.  Unless a found entry refuses, copies the vector to the target after one of two requests succeeds.
 * * `sub_E6CC0`.  Returns what `sub_E6B40` returns, as a byte.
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
struct Target { char pad[48]; Vec vector; };
struct Object {
    int (**methods)(Object *, int);
    char pad4[16];
    Target *target;
};
struct State { char pad[16]; Object *object; char pad14[12]; Vec vector; };
struct Entry;

Entry *sub_11A50(Object *, int);
bool sub_13C10(Object *, int);
bool sub_BEE48(Object *, int, int);
unsigned char sub_C6DE0(Entry *, int);
}

static inline bool apply(Object *object, int id, const Vec &v)
{
    if (!sub_BEE48(object, id, 1))
        return false;
    object->target->vector = v;
    return true;
}

extern "C" bool sub_E6B40(State *p)
{
    Entry *entry = sub_11A50(p->object, 227);
    if (!entry || sub_C6DE0(entry, 3)) {
        if (sub_13C10(p->object, 686)) {
            Object *object = p->object;
            if (sub_BEE48(object, 687, 1)) {
                object->target->vector = p->vector;
                return true;
            }
        }
        int id = p->object->methods[22](p->object, 8);
        Vec v = p->vector;
        if (apply(p->object, id, v))
            return true;
    }
    return false;
}

extern "C" unsigned char sub_E6CC0(State *p)
{
    return sub_E6B40(p);
}
