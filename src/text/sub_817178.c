/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * One routine.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_817178`
 * Address  : 0x00817178
 * Extent   : 0x00817178 .. 0x008171E8 (112 bytes, 28 instructions)
 * Callee   : `sub_8284E0`, at 0x008284E0 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slot     : 0x008ACFE0 (disc)
 * Global   : `g_10862D58`, at 0x10862D58 (disc)
 * Global   : `g_10143B94`, at 0x10143B94 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-exceptions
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
 * of the European disc, 112 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_817178`.  Fills the allocator's parameters once, from the page size,
 *   and aborts when that size is not a power of two.
 *
 * What is still a hypothesis
 * --------------------------
 * * The language.  The file is C. The bytes of most bodies do not tell
 *   the two languages apart.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The names.  Each `sub_` name is an alias: it says the place on the
 *   US disc where the function lies.
 *
 * Reopening condition
 * -------------------
 * The source matches the European disc. The gate has to be run on the
 * US disc before the bodies are proven there.
 */

struct Params_816EF8 {
    unsigned int magic;
    unsigned int page_size;
    unsigned int f_8;
    unsigned int f_c;
    unsigned int f_10;
    unsigned int f_14;
};

extern struct Params_816EF8 g_10862D58;
extern unsigned int g_10143B94;
extern void sub_8284E0(void) __attribute__((noreturn));

void sub_817178(void)
{
    if (g_10862D58.page_size == 0) {
        unsigned int size = g_10143B94;
        g_10862D58.f_14 = 7;
        g_10862D58.magic = 0x58585858;
        g_10862D58.f_c = size;
        g_10862D58.f_10 = size - 1;
        g_10862D58.page_size = size;
        g_10862D58.f_8 = size;
        if ((size & (size - 1)) != 0)
            sub_8284E0();
    }
}
