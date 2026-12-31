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
 * Symbol   : `sub_11BA50`
 * Address  : 0x0011BA50
 * Extent   : 0x0011BA50 .. 0x0011BC18 (456 bytes, 114 instructions)
 * Symbol   : `sub_11BC18`
 * Address  : 0x0011BC18
 * Extent   : 0x0011BC18 .. 0x0011BC3C (36 bytes, 9 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_120F0`, at 0x000120F0 (disc)
 * Callee   : `sub_123A0`, at 0x000123A0 (disc)
 * Callee   : `sub_13200`, at 0x00013200 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00891928 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 492 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_11BA50`.  Tests a flag on the source or rolls a random threshold,
 *   then attempts action 19 (if flagged) and action 18 on its object.
 * * `sub_11BC18`.  Calls `sub_11BA50` and returns the low byte of the result.
 *
 * What is still a hypothesis
 * --------------------------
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
 * * The extent.  The last 4 bytes of `sub_11BA50` are a `nop` the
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

extern "C" {
struct Object;
struct State;

extern unsigned int g_106755B0;
void *sub_123A0(void *);
void *sub_120F0(void *);
unsigned short *sub_13200(void *);
unsigned char sub_11330(void *);
unsigned char sub_BEE48(Object *, int, int);

struct Object {
    int (**methods)(Object *, int);
};

struct State {
    void (**methods)(State *);
    void *source;
    char pad_8[8];
    Object *object;
    float value;
    unsigned char flag;
};

int sub_11BA50(State *p)
{
    unsigned int act = 0;
    if (sub_13200(sub_120F0(sub_123A0(p->source)))[1] & 1) {
        if (p->value <= 0.0f) {
            act = 1;
        }
    } else if (sub_11330(p->source)) {
        unsigned int next = g_106755B0 * 214013U + 2531011U;
        g_106755B0 = next >> 1;
        if ((next >> 8) * (1.0f / 16777216.0f) < 0.33f) {
            act = 1;
        } else {
            p->methods[3](p);
        }
    }
    if (!act)
        return 0;
    if (p->flag) {
        int id = p->object->methods[22](p->object, 19);
        if (sub_BEE48(p->object, id, 1))
            return 1;
    }
    int id = p->object->methods[22](p->object, 18);
    return sub_BEE48(p->object, id, 1);
}

unsigned char sub_11BC18(State *p)
{
    return sub_11BA50(p);
}
}
