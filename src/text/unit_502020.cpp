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
 * Symbol   : `sub_502020`
 * Address  : 0x00502020
 * Extent   : 0x00502020 .. 0x00502328 (776 bytes, 194 instructions)
 * Symbol   : `sub_502328`
 * Address  : 0x00502328
 * Extent   : 0x00502328 .. 0x00502338 (16 bytes, 4 instructions)
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x008A73B8 (disc)
 * Global   : `g_1064F430`, at 0x1064F430 (disc)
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
 * of the European disc, 792 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_502020` sets defaults, clears four records and sets ten descriptors.
 * * `sub_502328` invokes the initializer at the default priority.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 2 functions differs).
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
 * * The extent.  The last 4 bytes of `sub_502020` are a `nop` the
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

struct Descriptor {
    unsigned offset, format, address, control, remap, filter, size, pitch;

    void set(unsigned fmt, unsigned mode, unsigned map, unsigned dimensions,
             unsigned stride)
    {
        offset = 0;
        format = fmt;
        address = mode;
        control = 0x80000000;
        remap = map;
        filter = 0x02022000;
        size = dimensions;
        pitch = stride;
    }
};

struct Record {
    unsigned a, b, c, d;
    unsigned char flag, pad[15];

    void clear()
    {
        a = 0; b = 0; c = 0; d = 0;
        flag = 0;
    }
};

struct State {
    char pad0[0x100];
    unsigned width, height;
    char pad108[0x14];
    unsigned f11c, f120, f124;
    char pad128[8];
    unsigned f130, f134;
    char pad138[0x44];
    unsigned f17c;
    char pad180[0x10];
    unsigned f190, f194, f198, f19c, f1a0;
    char pad1a4[0x78];
    Descriptor first[5];
    char pad2bc[4];
    Record records[4];
    Descriptor last[5];
};

extern "C" State g_1064F430;

extern "C" void sub_502020(int initialize, int priority)
{
    if (initialize == 1 && priority == 0xffff) {
        State &s = g_1064F430;
        s.width = 960;
        s.height = 704;
        s.f120 = 2;
        s.f194 = 1;
        s.f198 = 0;
        s.f19c = 0;
        s.f1a0 = 0;
        s.f11c = 3;
        s.f124 = 1;
        s.f17c = 3;
        s.f130 = 13;
        s.f190 = 0;
        s.f134 = 0;
        s.records[0].clear();
        s.records[1].clear();
        s.records[2].clear();
        s.records[3].clear();
        s.last[0].set(0x1c629, 0x30101, 0xaae4, 0x800080, 0x100000);
        s.first[0].set(0x18629, 0x30101, 0x55ff, 0x100010, 0x100000);
        s.first[1].set(0x18629, 0x30101, 0xff, 0x100010, 0x100000);
        s.last[1].set(0x18629, 0x30101, 0x5ff, 0x100010, 0x100000);
        s.first[2].set(0x18629, 0x30101, 0x1ff, 0x100010, 0x100000);
        s.first[3].set(0x1a529, 0x31101, 0xaae4, 0x10001, 0x100004);
        s.first[4].set(0x1a529, 0x31101, 0xaae4, 0x10001, 0x100004);
        s.last[2].set(0x1862d, 0x30101, 0xff, 0x100010, 0x100000);
        s.last[3].set(0x1a529, 0x30303, 0xaae4, 0x10001, 0x100004);
        s.last[4].set(0x1a529, 0x30303, 0xaae4, 0x10001, 0x100004);
    }
}

extern "C" void sub_502328()
{
    sub_502020(1, (unsigned short)-1);
}
