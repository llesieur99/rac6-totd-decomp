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
 * Symbol   : `sub_22C358`
 * Address  : 0x0022C358
 * Extent   : 0x0022C358 .. 0x0022C3C8 (112 bytes, 28 instructions)
 * Symbol   : `sub_22C3C8`
 * Address  : 0x0022C3C8
 * Extent   : 0x0022C3C8 .. 0x0022C41C (84 bytes, 21 instructions)
 * Symbol   : `sub_22C420`
 * Address  : 0x0022C420
 * Extent   : 0x0022C420 .. 0x0022C484 (100 bytes, 25 instructions)
 * Callee   : `sub_1EF878`, at 0x001EF878 (disc)
 * Callee   : `sub_14340`, at 0x00014340 (disc)
 * Callee   : `sub_10F60`, at 0x00010F60 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00897160 (disc)
 * Global   : `g_100608C0`, at 0x100608C0 (disc)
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
 * of the European disc, 296 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_22C358`.  It asks `sub_1EF878`, with the float `g_100608C0`, for
 *   a vector of its second argument, and returns it; if the call fails it
 *   returns the vector at 0x20 of the object at 0x14 of that argument.
 * * `sub_22C3C8`.  It calls `sub_14340` and `sub_10F60` on the address
 *   0x1120 bytes into its second argument.
 * * `sub_22C420`.  It takes the vector from `sub_22C358` and hands a copy
 *   of it to `sub_22C3C8`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (2 of its 3 functions differ).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (3 of its 3 functions differ).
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
struct vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct source {
    char pad[32];
    vec4 value;
};

struct object {
    char pad[20];
    source *fallback;
    char gap[0x1120 - 24];
    char member[1];
};

struct owner {
    char pad[20];
    object *item;
};

extern float g_100608C0;
extern bool sub_1EF878(object *, vec4 *, float);
extern void sub_14340(void *);
extern void sub_10F60(void *, vec4 *);

vec4 sub_22C358(owner *, object *p)
{
    source *fallback = p->fallback;
    vec4 result;
    if (!sub_1EF878(p, &result, g_100608C0))
        result = fallback->value;
    return result;
}

void sub_22C3C8(owner *, object *p, vec4 *value)
{
    sub_14340(p->member);
    sub_10F60(p->member, value);
}

void sub_22C420(owner *p)
{
    vec4 copy;
    vec4 result = sub_22C358(p, p->item);
    copy = result;
    sub_22C3C8(p, p->item, &copy);
}
}
