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
 * Symbol   : `sub_1E1AA0`
 * Address  : 0x001E1AA0
 * Extent   : 0x001E1AA0 .. 0x001E1BE0 (320 bytes, 80 instructions)
 * Symbol   : `sub_1E1BE0`
 * Address  : 0x001E1BE0
 * Extent   : 0x001E1BE0 .. 0x001E1BF0 (16 bytes, 4 instructions)
 * Callee   : `sub_10D10`, at 0x00010D10 (disc)
 * Callee   : `sub_12EF0`, at 0x00012EF0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor gives
 * Slots    : 0x008954D4, 0x008954D8, 0x008954DC, 0x008954E0,
 *            0x008954E4 (disc)
 * BSS      : `g_101D5C30`, at 0x101D5C30 (disc), 120 bytes
 * Global   : `g_0084A3C8`, at 0x0084A3C8 (disc)
 * Global   : `g_0084A398`, at 0x0084A398 (disc)
 * Global   : `g_008567E0`, at 0x008567E0 (disc)
 * Global   : `g_0084A380`, at 0x0084A380 (disc)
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
 * of the European disc, 336 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_1E1AA0` constructs or destroys the static object at priority 65535.
 * * `sub_1E1BE0` requests destruction at that priority.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (1 of its 2 functions differs).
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


struct Table {
    void (*destroy)(unsigned long long);
};

extern "C" {
extern Table g_0084A3C8, g_0084A398, g_008567E0, g_0084A380;
void sub_10D10(unsigned long long);
void sub_12EF0(void *);
}

struct Member {
    char data[8];
    Member() { sub_12EF0(this); }
};

struct Base {
    Table *table;
    char pad[4];
    Member member;
    char data[16];
    Base() : table(&g_008567E0) { sub_10D10((unsigned int)data); }
};

inline void *operator new[](__SIZE_TYPE__, void *p) { return p; }
struct Item : Base {
    Item()
    {
        table = &g_0084A380;
        new (members) Member[6];
    }
    char members[6][8];
    char tail[8];
};

struct Header {
    Table *table;
    char pad[4];

    void construct() { table = &g_0084A3C8; }
    void destroy() { table = &g_0084A3C8; }
};

struct Storage : Header {
    char items[sizeof(Item)];
    char gap[16];
    char other[8];
};

Storage g_101D5C30;

extern "C" void sub_1E1AA0(int init, int priority)
{
    if (init == 1 && priority == 65535) {
        sub_10D10((unsigned long long)(unsigned int)&g_101D5C30 + 112);
        g_101D5C30.construct();
        g_101D5C30.table = &g_0084A398;
        new (g_101D5C30.items) Item[1];
    }
    if (init == 0 && priority == 65535) {
        g_101D5C30.table = &g_0084A398;
        unsigned long long base = (unsigned int)&g_101D5C30;
        unsigned long long cursor = base + sizeof(g_101D5C30.items);
        while (cursor != base) {
            cursor -= sizeof(Item);
            char *entry = reinterpret_cast<char *>((unsigned int)cursor);
            Item *item = reinterpret_cast<Item *>(entry + sizeof(Header));
            item->table->destroy(cursor + sizeof(Header));
        }
        g_101D5C30.destroy();
    }
}

extern "C" void sub_1E1BE0()
{
    sub_1E1AA0(0, 65535);
}
