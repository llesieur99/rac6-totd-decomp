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
 * Symbol   : `sub_3CAEB8`
 * Address  : 0x003CAEB8
 * Extent   : 0x003CAEB8 .. 0x003CB014 (348 bytes, 87 instructions)
 * Symbol   : `sub_3CB018`
 * Address  : 0x003CB018
 * Extent   : 0x003CB018 .. 0x003CB0E8 (208 bytes, 52 instructions)
 * Callee   : `sub_24EC28`, at 0x0024EC28 (disc)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_2506B8`, at 0x002506B8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x008A3A9C, 0x008A3AB4, 0x008A3AB8 (disc)
 * Global   : `g_10675540`, at 0x10675540 (disc)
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
 * of the European disc, 556 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_3CAEB8`.  Copies a transform, updates flags and weights, and creates a handle.
 * * `sub_3CB018`.  Creates an object of type 0x447 and calls `sub_3CAEB8`.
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

struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

union Pos {
    Vec v;
    unsigned long long u[2];
};

struct Owner {
    char pad[0x14];
    unsigned int id;
};

struct State {
    char pad_0[0xC];
    float size;
    char pad_10[0x8];
    float value;
    unsigned int first;
    unsigned int second;
    float a;
    float b;
    float c;
    float d;
    unsigned char flag;
    unsigned short lo;
    unsigned short hi;
};

struct Basis {
    Vec v[3];
};

struct Object {
    Basis basis;
    Pos pos;
    Owner *owner;
    char pad_44[0x20];
    unsigned int id;
    unsigned int flags;
    char pad_6c[0x10];
    float a;
    char pad_80[0x50];
    float b;
    char pad_d4[0x78];
    float weight;
};

struct __attribute__((aligned(16))) Request {
    unsigned int id;
    char pad_4[0x60];
    unsigned int count;
    char pad_68[0x16];
    unsigned char flag;
    unsigned char last;
};

struct Handle {
    unsigned short lo;
    unsigned short hi;
};

struct Result {
    char pad[0x40];
    State *state;
};

extern char g_10675540[];
void sub_24EC28(void *, int);
void sub_252E28(void *, int);
void sub_24F0E8(Handle *, void *);
Result *sub_2506B8(char *, Vec *, int, int, int);

void sub_3CAEB8(State *p, Object *first, Object *second, float value, unsigned char flag)
{
    p->first = first->id;
    p->second = second->id;
    p->value = value;
    p->flag = flag;
    second->pos = first->pos;
    second->basis = first->basis;
    second->flags |= 2;
    first->flags |= 2;
    sub_24EC28(second, 0);
    sub_24EC28(first, 0);
    second->weight = 0.0f;
    first->weight = 1.0f;
    p->a = first->a;
    p->b = second->a;
    p->c = first->b;
    p->d = second->b;
    Request request;
    sub_252E28(&request, 91);
    request.flag = 1;
    request.id = first->owner->id;
    request.count = 1;
    Handle handle;
    sub_24F0E8(&handle, &request);
    p->lo = handle.lo;
    p->hi = handle.hi;
}

static inline Vec makeVec(float x, float y, float z, float w)
{
    Vec v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

State *sub_3CB018(Object *first, Object *second, float value, unsigned char flag)
{
    Vec origin = makeVec(0.0f, 0.0f, 0.0f, 0.0f);
    State *p = sub_2506B8(g_10675540, &origin, 0x447, 0, 0)->state;
    p->size = 2048.0f;
    sub_3CAEB8(p, first, second, value, flag);
    return p;
}

}
