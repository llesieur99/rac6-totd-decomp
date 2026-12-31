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
 * Symbol   : `sub_20BE38`
 * Address  : 0x0020BE38
 * Extent   : 0x0020BE38 .. 0x0020BF50 (280 bytes, 70 instructions)
 * Symbol   : `sub_20C248`
 * Address  : 0x0020C248
 * Extent   : 0x0020C248 .. 0x0020C27C (52 bytes, 13 instructions)
 * Callee   : `sub_1EA5D0`, at 0x001EA5D0 (disc)
 * Callee   : `sub_2031D0`, at 0x002031D0 (disc)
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
 * of the European disc, 332 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_20BE38`.  Looks up an object, loads and negates a 4-float vector,
 *   and stores the flag, validity byte, and negated vector on success (or
 *   clears the validity byte on failure).
 * * `sub_20C248`.  Calls `sub_2031D0` and tail-calls `sub_20BE38`.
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
 * * The extent.  The last 4 bytes of `sub_20BE38` are a `nop` the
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

extern "C" {
struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

inline Vec makeVec(float x, float y, float z, float w)
{
    Vec v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct Result {
    char *object;
};

struct Record {
    char pad[0x30];
    Vec vector;
    char pad40[0x4C];
    unsigned char flag;
    unsigned char pad8d;
    unsigned char valid;
};

struct State {
    char pad[0x04];
    char *source;
    char pad8[0x5C];
    char *target;
};

Result *sub_1EA5D0(char *);
void sub_2031D0(State *);
void sub_20BE38(State *p);
void sub_20C248(State *p);
}

extern "C" void sub_20BE38(State *p)
{
    Result *r = sub_1EA5D0(p->source + 0x30);
    Record *out = (Record *)(p->target + 0x1FC0);
    if (r) {
        Vec v = *(Vec *)(r->object + 0x20);
        Vec neg = makeVec(-v.x, -v.y, -v.z, -v.w);
        out->flag = 1;
        out->valid = 1;
        out->vector = neg;
    } else {
        out->valid = 0;
    }
}

extern "C" void sub_20C248(State *p)
{
    sub_2031D0(p);
    sub_20BE38(p);
}
