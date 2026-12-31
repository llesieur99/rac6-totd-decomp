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
 * Symbol   : `sub_DC3C0`
 * Address  : 0x000DC3C0
 * Extent   : 0x000DC3C0 .. 0x000DC8A8 (1256 bytes, 314 instructions)
 * Symbol   : `sub_DC8A8`
 * Address  : 0x000DC8A8
 * Extent   : 0x000DC8A8 .. 0x000DC8CC (36 bytes, 9 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_120F0`, at 0x000120F0 (disc)
 * Callee   : `sub_123A0`, at 0x000123A0 (disc)
 * Callee   : `sub_13200`, at 0x00013200 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00890828, 0x00890838, 0x0089083C, 0x00890848 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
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
 * of the European disc, 1292 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_DC3C0`.  Checks animation/state progress, picks a random matching
 *   clip (first by the unit's field at 0x5B4, then by 0), triggers it via
 *   `sub_11230`, or falls back to `sub_BEE18` and virtual calls.
 * * `sub_DC8A8`.  Calls `sub_DC3C0` and returns the byte result.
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

typedef unsigned int Word;

struct Clip {
    char data[32];
};

struct Model {
    char pad[0x16];
    unsigned short count;
    char pad18[0x28];
    Clip *clips;
};

struct Entry {
    char pad_0[0x54];
    Model *model;
};

struct ClipInfo {
    Word kind;
    Word variant;
};

struct UnitTable {
    char pad_0[0x58];
    int (*select)(void *, int);
    char pad_5c[0x30];
    void (*fn_8c)(void *);
};

struct Unit {
    UnitTable *table;
    char pad4[0x10];
    Entry *entry;
    char pad18[0x59C];
    Word f5b4;
};

struct Obj {
    char pad_0[0x4];
    Entry *anim;
    char pad_8[0x8];
    Unit *owner;
    float timer;
    unsigned char flag_18;
    char pad_19[0x3];
    Word limit;
    Word count;
};

extern "C" {
extern Word g_106755B0;
Word sub_123A0(Entry *);
Word sub_120F0(Word);
unsigned char *sub_13200(Word);
unsigned char sub_11330(Entry *);
const ClipInfo *sub_13670(Clip *);
void sub_11230(Entry *, Clip *, float, float, float);
unsigned char sub_BEE18(Unit *, int, int);

unsigned char sub_DC3C0(Obj *p0);
unsigned char sub_DC8A8(Obj *p0);
}

static inline Model *unit_model(Unit *u) { return u->entry->model; }
static inline Word model_count(Model *m) { return m->count; }
static inline Word clip_count(Unit *u) { return model_count(unit_model(u)); }

static inline Word random_below(Word n)
{
    g_106755B0 = (g_106755B0 * 214013u + 2531011u) >> 1;
    return g_106755B0 % n;
}

static inline Word find_clip(Unit *u, Word kind, Word variant)
{
    Word first = -1, count = 0, i;
    for (i = 0; i < clip_count(u); ++i) {
        const ClipInfo *info = sub_13670(&u->entry->model->clips[i]);
        if (info->kind == kind && info->variant == variant) {
            ++count;
            if (first == -1)
                first = i;
        }
    }
    if (count > 1) {
        Word choice = random_below(count);
        for (i = 0; i < clip_count(u); ++i) {
            const ClipInfo *info = sub_13670(&u->entry->model->clips[i]);
            if (info->kind == kind && info->variant == variant) {
                if (choice-- == 0) {
                    first = i;
                    break;
                }
            }
        }
    }
    return first;
}

static inline Word pick_clip(Unit *u, Word kind, Word variant)
{
    Word index = find_clip(u, kind, variant);
    if (index == -1)
        index = find_clip(u, kind, 0);
    return index;
}

extern "C" unsigned char sub_DC3C0(Obj *p0)
{
    Word a = sub_123A0(p0->anim);
    Word b = sub_120F0(a);
    unsigned char *c = sub_13200(b);

    bool finish = false;
    if ((*(unsigned short *)(c + 2) & 1) != 0) {
        if (p0->timer <= 0.0f)
            finish = true;
    } else {
        if (sub_11330(p0->anim)) {
            p0->count++;
            if (p0->count < p0->limit) {
                Unit *owner = p0->owner;
                Word idx = pick_clip(owner, 7, owner->f5b4);
                if (idx != -1) {
                    Entry *anim = p0->anim;
                    sub_11230(anim, &anim->model->clips[idx], 0.0f, 1.0f, 0.05f);
                    p0->owner->table->fn_8c(p0->owner);
                    return 0;
                }
                Unit *o = p0->owner;
                int v = o->table->select(o, 18);
                if (!sub_BEE18(p0->owner, v, 1)) {
                    p0->owner->table->fn_8c(p0->owner);
                    return 0;
                }
                return 1;
            }
            finish = true;
        }
    }

    if (finish) {
        if (p0->flag_18 != 0) {
            Unit *o = p0->owner;
            int v = o->table->select(o, 19);
            if (sub_BEE18(p0->owner, v, 1))
                return 1;
        }
        Unit *o = p0->owner;
        int v = o->table->select(o, 18);
        return sub_BEE18(p0->owner, v, 1);
    }
    return 0;
}

extern "C" unsigned char sub_DC8A8(Obj *p0)
{
    return sub_DC3C0(p0);
}
