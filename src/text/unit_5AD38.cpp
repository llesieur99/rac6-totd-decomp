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
 * Symbol   : `sub_5AD38`
 * Address  : 0x0005AD38
 * Extent   : 0x0005AD38 .. 0x0005AD60 (40 bytes, 10 instructions)
 * Symbol   : `sub_5ADC8`
 * Address  : 0x0005ADC8
 * Extent   : 0x0005ADC8 .. 0x0005AEE8 (288 bytes, 72 instructions)
 * Symbol   : `sub_5AEE8`
 * Address  : 0x0005AEE8
 * Extent   : 0x0005AEE8 .. 0x0005AF6C (132 bytes, 33 instructions)
 * Callee   : `sub_3AD80`, at 0x0003AD80 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor gives
 * Slots    : 0x0088A414, 0x0088A418, 0x0088A41C, 0x0088A420,
 *            0x0088A424, 0x0088A428, 0x0088A42C, 0x0088A430 (disc)
 * Global   : `g_101AFF88`, at 0x101AFF88 (disc)
 * Global   : `g_10060194`, at 0x10060194 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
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
 * of the European disc, 460 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_5AD38` returns the entry pointer for tag 1340 or null.
 * * `sub_5ADC8` tests a pending call and samples the RNG after a delay.
 * * `sub_5AEE8` initializes the fields around the call to sub_5ADC8.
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

struct Timer {
    char pad[8];
    float last;
};

struct State {
    unsigned int value;
    float start;
    unsigned char active;
};

struct Entry {
    char pad[4];
    float value;
};

struct Clock {
    char pad[0xb4];
    float now;
};

struct Object {
    char pad[0x10];
    void *owner;
    State state;
    char pad20[8];
    float value;
    float delay;
    unsigned char active;
};

extern Timer g_101AFF88;
extern unsigned char g_10060194;
extern Clock g_10731D00;
extern unsigned int g_106755B0;
extern "C" unsigned char sub_3AD80(void *, int, int, int);

extern "C" void *sub_5AD38(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0x38;

    if (*(const int *)(entry + 0x8) == 1340)
        return *(void *const *)entry;
    return 0;
}

extern "C" void sub_5ADC8(Object *object)
{
    if (g_10060194 && sub_3AD80(object->owner, 183, 0, 0)) {
        g_10060194 = 0;
        g_101AFF88.last = g_10731D00.now;
    } else {
        double now = g_10731D00.now;
        if (now - g_101AFF88.last > 10.0f) {
            unsigned next = g_106755B0 * 214013u + 2531011u;
            g_106755B0 = next >> 1;
            if ((next >> 8) * (1.0f / 16777216.0f) < 0.1f) {
                g_101AFF88.last = now;
                sub_3AD80(object->owner, 183, 0, 0);
            }
        }
    }
}

extern "C" void sub_5AEE8(Object *object)
{
    Entry *entry = static_cast<Entry *>(sub_5AD38(reinterpret_cast<const char *>(object)));
    object->delay = 5.0f;
    object->value = entry->value;
    object->active = 1;
    sub_5ADC8(object);
    State *state = &object->state;
    state->active = 1;
    state->value = 0;
    state->start = g_10731D00.now;
}
