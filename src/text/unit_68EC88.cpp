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
 * Symbol   : `sub_68EC88`
 * Address  : 0x0068EC88
 * Extent   : 0x0068EC88 .. 0x0068EEC8 (576 bytes, 144 instructions)
 * Symbol   : `sub_68EEC8`
 * Address  : 0x0068EEC8
 * Extent   : 0x0068EEC8 .. 0x0068EF30 (104 bytes, 26 instructions)
 * Callee   : `sub_59DF80`, at 0x0059DF80 (disc)
 * Callee   : `sub_59E190`, at 0x0059E190 (disc)
 * Callee   : `sub_59E390`, at 0x0059E390 (disc)
 * Callee   : `sub_59E580`, at 0x0059E580 (disc)
 * Callee   : `sub_59E660`, at 0x0059E660 (disc)
 * Callee   : `sub_651450`, at 0x00651450 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slots    : 0x008AA310, 0x008AA314, 0x008AA318, 0x008AA31C (disc)
 * Global   : `g_10373F44`, at 0x10373F44 (disc)
 * Global   : `g_10727030`, at 0x10727030 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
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
 * of the European disc, 680 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * sub_68EC88 copies a transform into an entry and updates its associated objects.
 * * sub_68EEC8 looks up the short identifier before forwarding the transform.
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
 * * The extent.  The last 4 bytes of `sub_68EC88` are a `nop` the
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

struct Result { void (**methods)(Result *); };
struct Manager;
struct Methods {
    char pad[40];
    Item *(*get)(Manager *, int);
    Result *(*bind)(Manager *, Item *, int, int, int);
};
struct Manager { Methods *methods; };
struct Settings { char pad[164]; float value; char gap[40]; int enabled; };
extern "C" {
extern Manager *g_10727030;
extern int g_10373F44;
extern Settings g_10731D00;
extern void sub_59DF80(void *, void *, void *);
extern void sub_59E190(void *, void *, void *, void *, Item *, Position *, float, void *);
extern void sub_59E390(void *, float);
extern void sub_59E580(Item *);
extern void sub_59E660(char *, char *, float, unsigned);
extern unsigned short sub_651450(int);

Item *sub_68EC88(int id, int arg, const Position *position, const Matrix *matrix, float scale)
{
    Item *e = g_10727030->methods->get(g_10727030, id);
    if (e) {
        Matrix copy = *matrix;
        e->position = *position;
        e->matrix = copy;
        e->scale = scale;
        if (e->type != 0xffff) {
            sub_59DF80(e->f_80, e->f_84, e->f_88);
            sub_59E190(e->f_80, e->kind->f_48, e->f_88, e->kind->f_4c, e, &e->position, e->scale, e->f_98);
        }
        Result *result = g_10727030->methods->bind(g_10727030, e, arg, 0, 0);
        result->methods[2](result);
        if (e->f_94 && g_10373F44 == 1 && g_10731D00.enabled)
            sub_59E390(e->f_94, g_10731D00.value);
        sub_59E580(e);
        sub_59E660((char *)e + 112, (char *)e + 336, 10.0f, (e->flags >> 29) & 1);
    }
    return e;
}

Item *sub_68EEC8(int source, int arg, const Position *position, const Matrix *matrix, float scale)
{
    return sub_68EC88(sub_651450(source), arg, position, matrix, scale);
}
}
