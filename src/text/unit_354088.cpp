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
 * Symbol   : `sub_354088`
 * Address  : 0x00354088
 * Extent   : 0x00354088 .. 0x003541B8 (304 bytes, 76 instructions)
 * Symbol   : `sub_354230`
 * Address  : 0x00354230
 * Extent   : 0x00354230 .. 0x003542D8 (168 bytes, 42 instructions)
 * Callee   : `sub_24EC38`, at 0x0024EC38 (disc)
 * Callee   : `sub_24EF38`, at 0x0024EF38 (disc)
 * Callee   : `sub_24F0B8`, at 0x0024F0B8 (disc)
 * Callee   : `sub_24F7F8`, at 0x0024F7F8 (disc)
 * Callee   : `sub_24F9A8`, at 0x0024F9A8 (disc)
 * Callee   : `sub_24FB88`, at 0x0024FB88 (disc)
 * Callee   : `sub_251828`, at 0x00251828 (disc)
 * Callee   : `sub_2526B8`, at 0x002526B8 (disc)
 * Callee   : `sub_252F58`, at 0x00252F58 (disc)
 * Callee   : `sub_253048`, at 0x00253048 (disc)
 * Callee   : `sub_309778`, at 0x00309778 (disc)
 * Callee   : `sub_463180`, at 0x00463180 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x008A16D0 (disc)
 * Global   : `g_101EFAE8`, at 0x101EFAE8 (disc)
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
 * of the European disc, 472 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_354088`.  Calls `sub_251828` on the part at +108 when its field +68 is not -1, then calls `sub_24F7F8` on the entry when its state is 0 and `sub_24EC38` says so, else `sub_2526B8` for 22 when `sub_24F9A8` returns one.
 * * `sub_354230`.  Calls `sub_354088`, zeroes a global field, and calls five more routines on the object and three of its parts.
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
 * * The extent.  The last 4 bytes of `sub_354088` are a `nop` the
 *   compiler writes after its last return, inside the function's
 *   section.
 * * A return type.  The return of `sub_24EF38` is read as `int` here;
 *   other files declare it a pointer, and with a pointer this file does
 *   not match.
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

struct Entry { char pad[100]; unsigned state; };
struct World { char pad[8468]; Entry *entry; };
struct Source { void *(**methods)(Source *); };
struct Status { char pad[8]; unsigned value; };

extern "C" {
extern Status g_101EFAE8[];
extern void sub_251828(char *);
extern void *sub_24FB88();
extern int sub_24EF38(void *);
extern Source *sub_24F0B8();
extern unsigned char sub_24EC38(Entry *, void *, int);
extern void sub_24F7F8(Entry *);
extern char *sub_24F9A8(void *, int);
extern void sub_2526B8(World *, int, int);
extern void sub_252F58(char *);
extern void sub_253048(char *, int);
extern char *sub_309778(char *);
extern void sub_463180(char *);

static inline bool held(char *part)
{
    return *(int *)(part + 68) != -1;
}

void sub_354088(char *object)
{
    char *part = object + 108;
    if (held(part))
        sub_251828(part);
    int world = sub_24EF38(sub_24FB88());
    Entry *entry = ((World *)world)->entry;
    Source *source = sub_24F0B8();
    void *value = source->methods[8](source);
    if (!entry->state && sub_24EC38(entry, value, 22)) {
        sub_24F7F8(entry);
        return;
    }
    if (sub_24F9A8((void *)world, 22))
        sub_2526B8((World *)world, 22, 0);
}

void sub_354230(char *object)
{
    sub_354088(object);
    g_101EFAE8->value = 0;
    sub_253048(object + 0x824, 0);
    sub_253048(object + 0x828, 0);
    sub_253048(object + 0x82c, 0);
    sub_463180(sub_309778(object));
    sub_252F58(object);
}
}
