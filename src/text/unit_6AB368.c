/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Functions of one source file: a routine and the functions that call
 * it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_6AB368`
 * Address  : 0x006AB368
 * Extent   : 0x006AB368 .. 0x006AB4B8 (336 bytes, 84 instructions)
 * Symbol   : `sub_6AB4B8`
 * Address  : 0x006AB4B8
 * Extent   : 0x006AB4B8 .. 0x006AB4BC (4 bytes, 1 instruction)
 * Symbol   : `sub_6AB4C0`
 * Address  : 0x006AB4C0
 * Extent   : 0x006AB4C0 .. 0x006AB4F8 (56 bytes, 14 instructions)
 * Symbol   : `sub_6AB4F8`
 * Address  : 0x006AB4F8
 * Extent   : 0x006AB4F8 .. 0x006AB530 (56 bytes, 14 instructions)
 * Callee   : `sub_6AAE38`, at 0x006AAE38 (disc)
 * Callee   : `sub_69F608`, at 0x0069F608 (disc)
 * Callee   : `sub_6A0348`, at 0x006A0348 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008AA6B8 (disc)
 * Global   : `g_10731E20`, at 0x10731E20 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 452 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_6AB368`.  Drain the list and return its entries and two optional members to the pool.
 * * `sub_6AB4B8`.  Drain the list and release the members.
 * * `sub_6AB4C0`.  Release the members before the final call.
 * * `sub_6AB4F8`.  Release the members before the final call.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 4 functions differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (3 of its 4 functions differ).
 * * The language.  The file is C. The bytes of most bodies do not tell
 *   the two languages apart.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The file.  It holds the functions that show they share it; the
 *   game's file held others too, whose calls to these do not show it.
 * * The extent.  The last 4 bytes of `sub_6AB368` are the alignment `nop`
 *   at 0x006AB4B4, inside the function's section.
 * * The names.  Each `sub_` name is an alias: it says the place on the
 *   US disc where the function lies.
 *
 * Reopening condition
 * -------------------
 * The source matches the European disc. The gate has to be run on the
 * US disc before the bodies are proven there.
 */

struct Entry { struct Entry *next; };
struct Node { char pad[8]; struct Entry *entry; };
struct List { struct Node *head; unsigned int unused, count; };
struct Object {
    struct List list;
    char pad[0x38];
    struct Entry *a, *b;
    unsigned int f_4c;
};
struct Pool { unsigned int unused; struct Entry *head; char pad[12]; unsigned int count; };
extern struct Pool g_10731E20[];
extern void sub_6AAE38(struct Entry *);
extern void sub_69F608(struct List *, struct Node **);
extern void sub_6A0348(struct Object *);

void sub_6AB368(struct Object *obj)
{
    struct List *list = &obj->list;
    while (list->count) {
        struct Node *node = list->head;
        struct Entry *entry = node->entry;
        sub_6AAE38(entry);
        --g_10731E20->count;
        entry->next = g_10731E20->head;
        g_10731E20->head = entry;
        sub_69F608(list, &node);
    }
    if (obj->b) {
        sub_6AAE38(obj->b);
        struct Entry *entry = obj->b;
        --g_10731E20->count;
        entry->next = g_10731E20->head;
        g_10731E20->head = entry;
    }
    obj->b = 0;
    if (obj->a) {
        sub_6AAE38(obj->a);
        struct Entry *entry = obj->a;
        --g_10731E20->count;
        entry->next = g_10731E20->head;
        g_10731E20->head = entry;
    }
    obj->a = 0;
    obj->f_4c = 0;
}

void sub_6AB4B8(struct Object *obj)
{
    sub_6AB368(obj);
}

void sub_6AB4C0(struct Object *obj)
{
    sub_6AB368(obj);
    sub_6A0348(obj);
}

void sub_6AB4F8(struct Object *obj)
{
    sub_6AB368(obj);
    sub_6A0348(obj);
}
