/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_68D9E0` calls `sub_68D988`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_68D988`
 * Address  : 0x0068D988
 * Extent   : 0x0068D988 .. 0x0068D9E0 (88 bytes, 22 instructions)
 * Symbol   : `sub_68D9E0`
 * Address  : 0x0068D9E0
 * Extent   : 0x0068D9E0 .. 0x0068D9F0 (16 bytes, 4 instructions)
 * Callee   : `sub_63BC60`, at 0x0063BC60 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008AA300 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10725020`, at 0x10725020 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 104 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008AA300.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_68D988.c
 *     disc: match: 88 bytes at 0x68D988, and its TOC entries at 0x8AA300
 *     disc: match: 16 bytes at 0x68D9E0, and its TOC entries at 0x8AA300
 *
 * The file
 * --------
 * The call has no `nop` after it, and a call last in a function is a
 * jump: the compiler knew that the callee binds locally, which it does
 * for a function defined in the same file, and then never leaves the
 * linker a TOC to restore.  So the functions are written in one file, in
 * the order of their addresses, each routine declared before the first
 * function that calls it; `-ffunction-sections` puts each in a section of
 * its own, which the gate links at its address.  With the routine
 * declared apart, in a file of its own, the call is followed by a `nop`,
 * and the function is longer.  The pair is the one GCC writes for the
 * static objects of a file: `sub_68D988` constructs them when its
 * arguments are 1 and `0xFFFF` - initialise, at the default priority -,
 * and `sub_68D9E0` calls it with those values.
 *
 * What the code does
 * ------------------
 * * `sub_68D988`.  It tests `p0 == 1 && p1 == 0xFFFF`: when it holds, it
 *   calls `sub_63BC60`.
 * * `sub_68D9E0`.  It calls `sub_68D988` and passes it two arguments: 1
 *   and -1.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008AA300 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (one of its two functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

extern char g_10725020[];
extern void sub_63BC60(char *);
void sub_68D988(int p0, int p1);
void sub_68D9E0(void);

void sub_68D988(int p0, int p1)
{
    if (p0 == 1 && p1 == 0xFFFF) {
        sub_63BC60(g_10725020);
    }
}

void sub_68D9E0(void)
{
    sub_68D988(1, (unsigned short)-1);
}
