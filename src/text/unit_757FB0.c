/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_758014` calls `sub_757FB0`;
 * `sub_758068` calls `sub_757FB0`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_757FB0`
 * Address  : 0x00757FB0
 * Extent   : 0x00757FB0 .. 0x00758014 (100 bytes, 25 instructions)
 * Symbol   : `sub_758014`
 * Address  : 0x00758014
 * Extent   : 0x00758014 .. 0x00758068 (84 bytes, 21 instructions)
 * Symbol   : `sub_758068`
 * Address  : 0x00758068
 * Extent   : 0x00758068 .. 0x007580BC (84 bytes, 21 instructions)
 * Callee   : `sub_75EA88`, at 0x0075EA88 (disc)
 * Callee   : `sub_75EB88`, at 0x0075EB88 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008AC108 (disc), the first of the TOC entries the file
 *            reads
 * File TOC : 0x00857CDC (disc), the file's own TOC (-mminimal-toc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -mminimal-toc -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 268 bytes of
 *            the three functions are reproduced at their addresses, the
 *            linked TOC entry holds what the disc's holds at 0x008AC108
 *            and the linked file's TOC is the disc's bytes at 0x00857CDC.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_757FB0.c
 *     disc: match: 100 bytes at 0x757FB0, and its TOC entries at 0x8AC108,
 *       and its file's TOC at 0x857CDC
 *     disc: match: 84 bytes at 0x758014, and its TOC entries at 0x8AC108,
 *       and its file's TOC at 0x857CDC
 *     disc: match: 84 bytes at 0x758068, and its TOC entries at 0x8AC108,
 *       and its file's TOC at 0x857CDC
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
 * and the function is longer.  The functions read their entries through a
 * pointer to the file's own TOC (`-mminimal-toc`, docs/ABI.md), whose
 * entries the compiler writes in the order of their first use, function
 * after function: the file holds every function that reads it from the
 * first on, in the order of their addresses.
 *
 * What the code does
 * ------------------
 * * `sub_757FB0`.  It calls `sub_75EB88`.
 * * `sub_758014`.  It calls `sub_75EA88` and `sub_757FB0`.
 * * `sub_758068`.  It calls `sub_75EA88` and `sub_757FB0`.
 *
 * The TOC
 * -------
 * The functions read one entry of the TOC, at 0x008AC108: the pointer to
 * the file's own TOC, 0x8000 past its start.  The compiler writes the
 * file's entries in a section of the file's own (`.toc1`), a global's
 * address on four bytes and a float on eight, its bits then four bytes of
 * zeros; the link places it at 0x00857CDC, the `File TOC` line, and the
 * gate compares the linked bytes of the entry and of the file's TOC with
 * the disc's.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  GCC 4.0.2, the compiler of the SDK's previous
 *   generation, is the file's: the same file compiled with GCC 4.1.1, the
 *   one of the game's own files, fails (docs/COMPILER.md, the second
 *   compiler; each of its functions differs).
 * * The TOC.  `-mminimal-toc` is the file's: the same file without it
 *   fails (each of its functions differs).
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

extern void sub_75EB88(char *, float, float, float);
extern void sub_75EA88(char *, int, int);
void sub_757FB0(char *p0);
void sub_758014(char *p0);
void sub_758068(char *p0);

void sub_757FB0(char *p0)
{
    sub_75EB88((char *)p0, 1.0f, 1.0f, 1.0f);
    char *q0 = (char *)p0 + 0x14;
    sub_75EB88(q0, -1.0f, -1.0f, -1.0f);
}

void sub_758014(char *p0)
{
    sub_75EA88(p0, 0, 0);
    char *q0 = p0 + 0x14;
    sub_75EA88(q0, 0, 0);
    sub_757FB0(p0);
}

void sub_758068(char *p0)
{
    sub_75EA88(p0, 0, 0);
    char *q0 = p0 + 0x14;
    sub_75EA88(q0, 0, 0);
    sub_757FB0(p0);
}
