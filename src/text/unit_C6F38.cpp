/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_C6F38`: a leaf routine.
 * * `sub_C7210`: a routine of five calls and four branches.
 * * `sub_C7428`: a routine of one call and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C6F38`
 * Address  : 0x000C6F38
 * Extent   : 0x000C6F38 .. 0x000C6F4C (20 bytes, 5 instructions)
 * Symbol   : `sub_C7210`
 * Address  : 0x000C7210
 * Extent   : 0x000C7210 .. 0x000C7424 (532 bytes, 133 instructions)
 * Symbol   : `sub_C7428`
 * Address  : 0x000C7428
 * Extent   : 0x000C7428 .. 0x000C74FC (212 bytes, 53 instructions)
 * Callee   : `sub_116D0`, at 0x000116D0 (disc)
 * Callee   : `sub_10630`, at 0x00010630 (disc)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11B70`, at 0x00011B70 (disc)
 * Global   : `g_100197FC`, at 0x100197FC (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008902C0, 0x008902C8, 0x008902CC, 0x008902D0,
 *            0x008902D4, 0x008902D8, 0x008902DC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_C6F38.cpp
 *
 * The source of `sub_C7210` and `sub_C7428` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file
 * and share their types.  The names, the types and the layouts are
 * inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "actor.h"

typedef struct {
    char padding[121];
    unsigned char flags;
} Link;

typedef struct {
    char padding[64];
    Clip *clips;
    char padding44[36];
    unsigned int count;
} LinkModel;

typedef struct {
    char padding[80];
    unsigned short key;
    char padding52[2];
    LinkModel *model;
    char padding58[8];
    float weight;
    char padding64[28];
    Link *first;
    char padding84[4];
    Link *second;
    char padding8c[132];
    float scale;
    char padding114[4];
    unsigned long long enabled;
} LinkEntry;

typedef struct {
    char padding[20];
    LinkEntry *entry;
    char padding18[8];
    HandleRef handle;
    unsigned int variant, index;
} LinkObject;

extern const unsigned int g_100197FC[];

extern "C" unsigned int sub_C6F38(LinkObject *, unsigned int variant)
{
    return g_100197FC[variant];
}

extern "C" void sub_116D0(LinkEntry *, unsigned int, unsigned int);

extern "C" void sub_10630(LinkEntry *, int);

extern "C" void sub_10350(Link *, Link *);

extern "C" void sub_11230(LinkEntry *, Clip *, float, float, float);

static inline Word key_of(const HandleRef &h) { return (g_10027BE0 & h.v) >> g_10027BC0; }

static inline Entry *entry_at(Word id)
{
    Word index = id & 0xffff;
    if (index > g_1064FC80.last)
        return 0;
    Entry *entry = &g_1064FC80.entries[index];
    int different = (int)((entry->id - id) | (id - entry->id)) >> 31;
    return (Entry *)((Word)entry & ~different);
}

/* Starts an animation of the object's entry in place of another entry's. */
extern "C" void sub_C7210(LinkObject *object, HandleRef handle, unsigned int variant, unsigned int index)
{
    object->entry->enabled |= 1;
    object->entry->enabled &= ~(((1ULL << object->entry->model->count) - 1) << 1);
    sub_116D0(object->entry, 0, object->entry->model->count - 1);
    sub_10630(object->entry, 0);
    if (object->entry->key != 0xFFFF) {
        Link *first = object->entry->first;
        Link *second = object->entry->second;
        sub_10350(first, second);
        if (first)
            first->flags &= ~0x08;
        if (second)
            second->flags &= ~0x08;
    }
    object->handle = handle;
    LinkEntry *source = (LinkEntry *)entry_at(key_of(handle));
    object->entry->weight = source->weight;
    object->entry->scale = source->scale;

    object->variant = variant;
    LinkEntry *entry = object->entry;
    unsigned int clip = sub_C6F38(object, variant);
    sub_11230(entry, &entry->model->clips[clip], 0.0f, 1.0f, 0.05f);
    object->index = index;
}

extern "C" Entry *sub_11B70(int, int, Vec *, void *, float);

extern "C" void sub_C7428(HandleRef handle, unsigned int variant, unsigned int index)
{
    Entry *entry = lookup(handle);
    Entry *created = sub_11B70(121, 1253, &entry->pos, entry, 1.0f);
    sub_C7210((LinkObject *)created->unit, handle, variant, index);
}
