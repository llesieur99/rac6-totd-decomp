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
 * Symbol   : `sub_3C8B28`
 * Address  : 0x003C8B28
 * Extent   : 0x003C8B28 .. 0x003C8DB8 (656 bytes, 164 instructions)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor gives
 *            the function
 * Slots    : 0x008A39F4, 0x008A3A18 (disc), the TOC entries the file
 *            reads
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * Callee   : `sub_251BE8`, at 0x00251BE8 (disc)
 * Callee   : `sub_2502D8`, at 0x002502D8 (disc)
 * Callee   : `sub_250D28`, at 0x00250D28 (disc)
 * Callee   : `sub_24FA18`, at 0x0024FA18 (disc)
 * Callee   : `sub_24F578`, at 0x0024F578 (disc)
 * Callee   : `sub_251508`, at 0x00251508 (disc)
 * Callee   : `sub_2521E8`, at 0x002521E8 (disc)
 * Callee   : `sub_2516D8`, at 0x002516D8 (disc)
 * Callee   : `sub_24F058`, at 0x0024F058 (disc)
 * Callee   : `sub_2530E8`, at 0x002530E8 (disc)
 * Callee   : `sub_251DB8`, at 0x00251DB8 (disc)
 * Callee   : `sub_24FB18`, at 0x0024FB18 (disc)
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
 * of the European disc, 656 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_3C8B28`.  When the float at 0x70 is nonzero, it fills a query
 *   object on the stack and either performs a sphere query or iterates
 *   hits when entry 0x6C in `g_10723AC0` is valid.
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
 * * The extent.  The last 4 bytes of `sub_3C8B28` are a `nop` the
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

struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    r.w = a.w - b.w;
    return r;
}

struct QueryObj {
    char pad[0x38];
};

struct IterObj {
    char pad[0x28];
};

struct HitEntry {
    char pad[0x14];
    char *target;
};

struct TableEntry {
    char pad[0x90];
};

struct OwnerObj {
    char pad_0[0x6C];
    int f_6c;
    float f_70;
    float f_74;
    int f_78;
    int f_7c;
    unsigned int f_80;
    char pad_84[0x7C];
    struct Vec4 f_100;
};

extern "C" {
extern struct TableEntry *g_10723AC0;

void sub_251BE8(void *);
void sub_2502D8(void *, unsigned int, int);
void sub_250D28(void *, float, unsigned int, int, int, float);
void sub_24FA18(void *);
void sub_24F578(void *);
unsigned char sub_251508(void *);
struct HitEntry *sub_2521E8(void *);
int sub_2516D8(void *, void *);
void sub_24F058(void *, void *, Vec4, int);
void sub_2530E8(void *, int, int, int);
int sub_251DB8(void *, float, void *, void *);
void sub_24FB18(void *);

void sub_3C8B28(struct OwnerObj *p0);
}

extern "C" void sub_3C8B28(struct OwnerObj *p0)
{
    if (p0->f_70 == 0.0f)
        return;

    struct QueryObj query;
    sub_251BE8(&query);
    sub_2502D8(&query, 0, 1);
    sub_250D28(&query, p0->f_70, p0->f_80, p0->f_78, 0, 0.0f);

    if (p0->f_6c == -1 || &g_10723AC0[p0->f_6c] == 0) {
        struct IterObj other;
        sub_2530E8(&other, 2, 1, 1);
        sub_251DB8(&p0->f_100, p0->f_74, &other, &query);
        sub_24FB18(&other);
    } else {
        struct IterObj iter;
        sub_24FA18(&iter);
        while (sub_251508(&iter)) {
            struct HitEntry *hit = sub_2521E8(&iter);
            struct Vec4 *pos = (struct Vec4 *)(hit->target + 0x70);
            Vec4 diff = *pos - p0->f_100;
            if (sub_2516D8(pos, &g_10723AC0[p0->f_6c]))
                sub_24F058(hit->target, &query, diff, 0);
            sub_24F578(&iter);
        }
    }
}
