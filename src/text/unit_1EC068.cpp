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
 * Symbol   : `_Z41__static_initialization_and_destruction_0ii`
 * Address  : 0x001EC068
 * Extent   : 0x001EC068 .. 0x001EC170 (264 bytes, 66 instructions)
 * Symbol   : `_GLOBAL__I_g_101D5E98`
 * Address  : 0x001EC170
 * Extent   : 0x001EC170 .. 0x001EC180 (16 bytes, 4 instructions)
 * Callee   : `_ZN11class_10D10C1Ev`, at 0x00010D10 (disc)
 * Callee   : `_ZN11class_12EF0C1Ev`, at 0x00012EF0 (disc)
 * BSS      : `g_101D5E98`, at 0x101D5E98 (disc), 3696 bytes
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00895718, 0x00895750, 0x00895754, 0x00895758,
 *            0x0089575C (disc)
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
 * of the European disc, 280 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * The routine GCC writes to construct the file's static objects - one
 *   object of one class and five arrays of another, 8 bytes each - and
 *   the function that runs it at start-up.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (1 of its 2 functions differs).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The classes.  Each class name is the address of its constructor;
 *   the authors' names are not known. The two functions bear the names
 *   GCC gives the initialiser of a file's static objects.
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

struct class_10D10 {
    class_10D10();
    char pad_0[8];
};

struct class_12EF0 {
    class_12EF0();
    char pad_0[8];
};

struct Tables {
    char pad_0[0x9A8];
    class_10D10 handle;
    class_12EF0 first[64];
    class_12EF0 second[32];
    class_12EF0 third[32];
    class_12EF0 fourth[16];
    class_12EF0 fifth[8];
};

Tables g_101D5E98;
