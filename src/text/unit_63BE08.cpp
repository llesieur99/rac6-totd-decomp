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
 * Symbol   : `sub_63BE08`
 * Address  : 0x0063BE08
 * Extent   : 0x0063BE08 .. 0x0063BED8 (208 bytes, 52 instructions)
 * Symbol   : `sub_63BED8`
 * Address  : 0x0063BED8
 * Extent   : 0x0063BED8 .. 0x0063BEEC (20 bytes, 5 instructions)
 * Symbol   : `sub_63BEF0`
 * Address  : 0x0063BEF0
 * Extent   : 0x0063BEF0 .. 0x0063BF04 (20 bytes, 5 instructions)
 * Callee   : `sub_63BF20`, at 0x0063BF20 (disc)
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
 * of the European disc, 248 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_63BE08`.  Advances an iterator over `sub_63BF20()`'s virtual
 *   collection (count at slot 0x0c, item at slot 0x10) until non-null or end.
 * * `sub_63BED8`.  Sets `p0->index = -1` and calls `sub_63BE08(p0)`.
 * * `sub_63BEF0`.  Sets `p0->index = -1` and calls `sub_63BE08(p0)`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (1 of its 3 functions differs).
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

struct Collection_63BB88 {
    virtual void slot_00();
    virtual void slot_04();
    virtual void slot_08();
    virtual int count();
    virtual void *at(int idx);
};

struct Iter_63BB88 {
    void *cur;
    int index;
};

extern "C" {
Collection_63BB88 *sub_63BF20(void);
void sub_63BE08(Iter_63BB88 *p0);
void sub_63BED8(Iter_63BB88 *p0);
void sub_63BEF0(Iter_63BB88 *p0);
}

extern "C" void sub_63BE08(Iter_63BB88 *p0)
{
    do {
        int c = sub_63BF20()->count();
        p0->index++;
        if (c <= p0->index) {
            p0->cur = 0;
            return;
        }
        p0->cur = sub_63BF20()->at(p0->index);
    } while (p0->cur == 0);
}

extern "C" void sub_63BED8(Iter_63BB88 *p0)
{
    p0->index = -1;
    sub_63BE08(p0);
}

extern "C" void sub_63BEF0(Iter_63BB88 *p0)
{
    p0->index = -1;
    sub_63BE08(p0);
}
