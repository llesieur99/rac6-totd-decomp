/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Four functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_150398`: a routine of one call and four branches.
 * * `sub_150420`: a routine of one call and one branch.
 * * `sub_150748`: a routine of two calls.
 * * `sub_150788`: a routine of eight calls and 25 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_150398`
 * Address  : 0x00150398 (disc)
 * Extent   : 0x00150398 .. 0x00150420 (136 bytes, 34 instructions)
 * Symbol   : `sub_150420`
 * Address  : 0x00150420 (disc)
 * Extent   : 0x00150420 .. 0x00150624 (516 bytes, 129 instructions)
 * Symbol   : `sub_150748`
 * Address  : 0x00150748 (disc)
 * Extent   : 0x00150748 .. 0x00150788 (64 bytes, 16 instructions)
 * Symbol   : `sub_150788`
 * Address  : 0x00150788 (disc)
 * Extent   : 0x00150788 .. 0x00150AF0 (872 bytes, 218 instructions)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_D0B58`, at 0x000D0B58 (disc)
 * Callee   : `sub_D1120`, at 0x000D1120 (disc)
 * Callee   : `sub_D11C8`, at 0x000D11C8 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089270C, 0x00892710, 0x00892714, 0x00892718, 0x0089271C,
 *            0x00892720, 0x00892724, 0x00892728, 0x0089272C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_150398.c
 *
 * The source of `sub_150420`, `sub_150748` and `sub_150788` is by
 * cadelass, who wrote it from the European build, BCES00052 v01.00, and
 * matched it there.  Here it has the disc's addresses, and callers and
 * callees stand in one file and share their types.  The names, the types
 * and the layouts are inferences.
 *
 * The file is in C, though the game's own files are C++ where these
 * functions lie: the same statements in C++ give other bytes for one of
 * them, and no C++ form that gives the disc's is known (docs/COMPILER.md,
 * the language of the game's files).
 */

#include "clip_scan_direct.h"

typedef struct Record {
    char pad_0[4];
    struct Record *next;
    char pad_8[8];
    unsigned int kind;
    char pad_14[4];
    Handle handle;
} Record;

typedef struct {
    char pad_0[0x20];
    Vec target;
    char pad_30[0x14];
    Word clip;
    float f_48;
    float f_4c;
    Handle handle;
} Request;

typedef struct {
    char pad_0[4];
    Entry *entry;
    char pad_8[8];
    Unit *unit;
    char pad_14[0xC];
    Request request;
} Action;

void *sub_12960(void *list, int name);
Vec sub_11AC0(const Vec *, const Vec *);
void sub_D0B58(Request *, Word, float, float, float);
void sub_D1120(Request *);
void sub_D11C8(Request *);

static inline Entry *find_entry(Handle h)
{
    Word last = g_1064FC80.last;
    Word id = (h & g_10027BE0) >> g_10027BC0;
    Word index = id & 0xffff;
    if (last < index)
        return 0;
    Entry *entry = &g_1064FC80.entries[index];
    int different = (int)((entry->id - id) | (id - entry->id)) >> 31;
    return (Entry *)((Word)entry & ~different);
}

static inline Vec subtract(Vec a, const Vec *b)
{
    Vec r;
    r.x = a.x - b->x;
    r.y = a.y - b->y;
    r.z = a.z - b->z;
    r.w = a.w - b->w;
    return r;
}

static inline Vec add(const Vec *a, const Vec *b)
{
    Vec r;
    r.x = a->x + b->x;
    r.y = a->y + b->y;
    r.z = a->z + b->z;
    r.w = a->w + b->w;
    return r;
}

Record *sub_150398(Action *a)
{
    Record *record = (Record *)sub_12960((char *)a->unit + 8, 731);
    while (record != 0) {
        if (record->kind != 3) {
            Record *next = record->next;
        } else {
            return record;
        }
        record = record->next;
    }
    return 0;
}

void sub_150420(Action *a)
{
    Entry *other = find_entry(a->request.handle);
    Vec turn, d;
    d = subtract(other->pos, &a->entry->pos);
    turn = *(Vec *)(a->entry->pad + 16);
    d = sub_11AC0(&d, &turn);
    a->request.target = add(&a->entry->pos, &d);
}

void sub_150748(Action *a)
{
    sub_150420(a);
    sub_D1120(&a->request);
}

void sub_150788(Action *a)
{
    a->request.handle = sub_150398(a)->handle;
    Request *request = &a->request;
    sub_D0B58(request, a->unit->f550, 0.0f, 1.0f, 0.05f);
    sub_150420(a);
    request->clip = pick_clip(a->unit, 2, a->unit->f5b4);
    request->f_48 = 5.0f;
    request->f_4c = 0.1f;
    sub_D11C8(request);
}
