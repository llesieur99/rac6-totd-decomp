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
 * Address  : 0x00761550
 * Extent   : 0x00761550 .. 0x007616B4 (356 bytes, 89 instructions)
 * Symbol   : `_GLOBAL__D_g_108502C8`
 * Address  : 0x007616B4
 * Extent   : 0x007616B4 .. 0x007616C4 (16 bytes, 4 instructions)
 * Symbol   : `_GLOBAL__I_g_108502C8`
 * Address  : 0x007616C4
 * Extent   : 0x007616C4 .. 0x007616D4 (16 bytes, 4 instructions)
 * Callee   : `sub_758828`, at 0x00758828 (disc)
 * Callee   : `sub_758860`, at 0x00758860 (disc)
 * Callee   : `sub_62BAB0`, at 0x0062BAB0 (disc)
 * Global   : `g_108502C8`, at 0x108502C8 (disc)
 * Global   : `g_108502C4`, at 0x108502C4 (disc)
 * Global   : `g_108502C0`, at 0x108502C0 (disc)
 * Global   : `g_108502A4`, at 0x108502A4 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008AC130 (disc)
 * File TOC : 0x00857E0C (disc)
 * File slots : 0x00857E10, 0x00857E14, 0x00857E18, 0x00857E38,
 *            0x00857E4C, 0x00857E54, 0x00857E58, 0x00857E5C,
 *            0x00857E60 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $)
 * Flags    : -O2 -falign-functions=4 -fno-exceptions -mminimal-toc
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
 * of the European disc, 388 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * The routine.  It makes the three numbers and an empty string, or frees
 *   the string.
 * * `_GLOBAL__D_g_108502C8`.  It runs the routine to destroy.
 * * `_GLOBAL__I_g_108502C8`.  It runs the routine to construct.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-mminimal-toc` is the file's: without it the file fails
 *   (3 of its 3 functions differ).
 * * The compiler.  The functions lie in the range docs/COMPILER.md
 *   gives GCC 4.0.2, and the same file with GCC 4.1.1 does not
 *   reproduce them.
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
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

extern "C" void sub_758828(void *self, const char *text);
extern "C" void sub_758860(void *self);
extern "C" void sub_62BAB0(void *block, const char *file, int line, const char *function);

struct name_758828 {
    int value;
    name_758828(const char *text) { sub_758828(this, text); }
    ~name_758828() { sub_758860(this); }
};

struct pool_allocator {
    void deallocate(char *block, unsigned int)
    {
        sub_62BAB0(block, "../../anark_support/memory/pool_allocator.h", 62, "deallocate");
    }
};

struct pool_string {
    pool_allocator allocator;
    union {
        char buffer[16];
        char *pointer;
    } storage;
    unsigned int size;
    unsigned int reserved;

    pool_string() { tidy(false); }
    ~pool_string() { tidy(true); }

    void tidy(bool built, unsigned int new_size = 0)
    {
        if (built && 16 <= reserved)
            allocator.deallocate(storage.pointer, reserved + 1);
        reserved = 15;
        size = new_size;
        storage.buffer[new_size] = 0;
    }
};

int g_108502C8 = name_758828("ContractContext").value;
int g_108502C4 = name_758828("_AKContractClass").value;
int g_108502C0 = name_758828("__contractinitialized").value;
pool_string g_108502A4;
