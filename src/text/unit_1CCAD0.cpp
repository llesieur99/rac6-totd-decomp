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
 * Symbol   : `sub_1CCAD0`
 * Address  : 0x001CCAD0
 * Extent   : 0x001CCAD0 .. 0x001CCB88 (184 bytes, 46 instructions)
 * Symbol   : `sub_1CCB88`
 * Address  : 0x001CCB88
 * Extent   : 0x001CCB88 .. 0x001CCD20 (408 bytes, 102 instructions)
 * Symbol   : `sub_1CCD20`
 * Address  : 0x001CCD20
 * Extent   : 0x001CCD20 .. 0x001CCD34 (20 bytes, 5 instructions)
 * Symbol   : `sub_1CD120`
 * Address  : 0x001CD120
 * Extent   : 0x001CD120 .. 0x001CD2C8 (424 bytes, 106 instructions)
 * Symbol   : `sub_1CD2C8`
 * Address  : 0x001CD2C8
 * Extent   : 0x001CD2C8 .. 0x001CD2CC (4 bytes, 1 instruction)
 * Callee   : `sub_12830`, at 0x00012830 (disc)
 * Callee   : `sub_13E00`, at 0x00013E00 (disc)
 * Callee   : `sub_10770`, at 0x00010770 (disc)
 * Callee   : `sub_12980`, at 0x00012980 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00894DA0 (disc)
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
 * of the European disc, 1040 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_1CCAD0`: shows or hides the actor of the owner's target.
 * * `sub_1CCB88`: starts the owner's effect. `sub_1CCD20`: clears the flag and starts it.
 * * `sub_1CD120`: stops the owner's effect. `sub_1CD2C8`: the same, by jump.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 5 functions differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (3 of its 5 functions differ).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The extent.  The last 4 bytes of `sub_1CD120` are a `nop` the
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

#include "item_pool.h"

struct Actor;

struct ActorTable {
    char pad_0[0x2C];
    void (*show)(Actor *);
    void (*hide)(Actor *);
};

struct Actor {
    const ActorTable *table;
};

struct Node {
    char pad_0[0x40];
    Actor *actor;
};

struct Part {
    char pad_0[0x28];
    unsigned int flags;

    void start() { flags |= 2; }
    void stop() { flags &= ~2; }
};

struct Handle {
    unsigned int value;
};

struct Owner {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x13C];
    unsigned int flags;
    char pad_158[0x88];
    Part part;
    char pad_20c[0x5BE - 0x20C];
    unsigned char active;
    Handle handle;
    char pad_5c4[4];
    unsigned long long link;
    int target;
};

struct Params {
    unsigned int f_0;
    char pad_4[0x60];
    int f_64;
    char pad_68[0x16];
    unsigned char f_7e;
    char pad_7f;
} __attribute__((aligned(16)));

extern "C" {
extern unsigned long long g_10027BE0;
extern unsigned long long g_10027BC0;
Node *sub_12830(unsigned int);
bool sub_13E00(Actor *, int);
void sub_10770(Model *, void *, Model *);
void sub_12980(Model *, void *, Model *, void *, Item *, char *, float, void *);
void sub_137E0(Params *, int);
void sub_11070(Handle *, Params *);
void sub_10350(Model *, Model *);
void sub_103E0(Handle *, int);
void sub_1CCAD0(Owner *owner, int on);
void sub_1CCB88(Owner *owner);
void sub_1CCD20(Owner *owner);
void sub_1CD120(Owner *owner);
void sub_1CD2C8(Owner *owner);
}

extern "C" void sub_1CCAD0(Owner *owner, int on)
{
    if (owner->target == -1)
        return;
    Node *node = sub_12830(owner->target);
    if (!node)
        return;
    Actor *actor = node->actor;
    if (!actor)
        return;
    if (!sub_13E00(actor, 1617))
        return;
    if (on)
        actor->table->show(actor);
    else
        actor->table->hide(actor);
}

extern "C" void sub_1CCB88(Owner *owner)
{
    if (owner->active)
        return;
    Item *item = find_item((owner->link & g_10027BE0) >> g_10027BC0);
    if (item->type != 0xFFFF) {
        sub_10770(item->f_80, item->f_84, item->f_88);
        sub_12980(item->f_80, item->kind->f_48, item->f_88, item->kind->f_4c, item,
                  (char *)&item->position, item->scale, item->f_98);
    }
    owner->flags |= 4;
    owner->part.start();
    Params params;
    sub_137E0(&params, 75);
    params.f_0 = owner->f_14;
    params.f_7e = 1;
    params.f_64 = 1;
    Handle handle;
    sub_11070(&handle, &params);
    owner->handle = handle;
    owner->active = 1;
    sub_1CCAD0(owner, 0);
}

extern "C" void sub_1CCD20(Owner *owner)
{
    owner->active = 0;
    sub_1CCB88(owner);
}

extern "C" void sub_1CD120(Owner *owner)
{
    if (!owner->active)
        return;
    Item *item = find_item((owner->link & g_10027BE0) >> g_10027BC0);
    if (item->type != 0xFFFF) {
        Model *first = item->f_80;
        Model *second = item->f_88;
        sub_10350(first, second);
        if (first)
            first->flags &= ~8;
        if (second)
            second->flags &= ~8;
    }
    owner->flags &= ~4;
    owner->part.stop();
    sub_103E0(&owner->handle, 0);
    owner->active = 0;
    sub_1CCAD0(owner, 1);
}

extern "C" void sub_1CD2C8(Owner *owner)
{
    sub_1CD120(owner);
}
