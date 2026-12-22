/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_6F2BFC` calls `sub_6F29E4`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_6F29E4`
 * Address  : 0x006F29E4
 * Extent   : 0x006F29E4 .. 0x006F2A1C (56 bytes, 14 instructions)
 * Symbol   : `sub_6F2BFC`
 * Address  : 0x006F2BFC
 * Extent   : 0x006F2BFC .. 0x006F2C10 (20 bytes, 5 instructions)
 * Callee   : `sub_7E56E8`, at 0x007E56E8 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008AB56C (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10738CA0`, at 0x10738CA0 (disc)
 * Global   : `g_10738CAC`, at 0x10738CAC (disc)
 * Global   : `g_10738D00`, at 0x10738D00 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 76 bytes of the
 *            two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008AB56C.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_6F29E4.c
 *     disc: match: 56 bytes at 0x6F29E4, and its TOC entries at 0x8AB56C
 *     disc: match: 20 bytes at 0x6F2BFC, and its TOC entries at 0x8AB56C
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
 * and the function is longer.
 *
 * What the code does
 * ------------------
 * * `sub_6F29E4`.  It calls `sub_7E56E8` and writes one field.
 * * `sub_6F2BFC`.  It tests `*(const unsigned int *)g_10738D00 != 0`:
 *   when it holds, it calls `sub_6F29E4`.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008AB56C on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  GCC 4.0.2, the compiler of the SDK's previous
 *   generation, is the file's: the same file compiled with GCC 4.1.1, the
 *   one of the game's own files, fails (docs/COMPILER.md, the second
 *   compiler; one of its two functions differs).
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

struct sub_6F29E4_s0;
extern char g_10738D00[];
void sub_6F29E4(void);
void sub_6F2BFC(void);

struct sub_6F29E4_s0 {
    unsigned char f_0;
};

extern struct sub_6F29E4_s0 g_10738CA0[];
extern char g_10738CAC[];
extern void sub_7E56E8(char *, int);

void sub_6F29E4(void)
{
    sub_7E56E8(g_10738CAC, 1);
    g_10738CA0->f_0 = 1;
}

void sub_6F2BFC(void)
{
    if (*(const unsigned int *)g_10738D00 != 0) {
        sub_6F29E4();
    }
}
