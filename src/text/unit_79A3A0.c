/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Four functions of one source file, which keeps a TOC of its own: they
 * read its first entries.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_79A3A0`
 * Address  : 0x0079A3A0
 * Extent   : 0x0079A3A0 .. 0x0079A3E0 (64 bytes, 16 instructions)
 * Symbol   : `sub_79A404`
 * Address  : 0x0079A404
 * Extent   : 0x0079A404 .. 0x0079A440 (60 bytes, 15 instructions)
 * Symbol   : `sub_79A440`
 * Address  : 0x0079A440
 * Extent   : 0x0079A440 .. 0x0079A47C (60 bytes, 15 instructions)
 * Symbol   : `sub_79A4D8`
 * Address  : 0x0079A4D8
 * Extent   : 0x0079A4D8 .. 0x0079A530 (88 bytes, 22 instructions)
 * Callee   : `sub_76238C`, at 0x0076238C (disc)
 * Callee   : `sub_783A40`, at 0x00783A40 (disc)
 * Callee   : `sub_785934`, at 0x00785934 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008AC18C (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_1013712C`, at 0x1013712C (disc)
 * Global   : `g_10850610`, at 0x10850610 (disc)
 * Global   : `g_10850698`, at 0x10850698 (disc)
 * File TOC : 0x0085919C (disc), the file's own TOC (-mminimal-toc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -mminimal-toc -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 272 bytes of
 *            the four functions are reproduced at their addresses, the
 *            linked TOC entry holds what the disc's holds at 0x008AC18C
 *            and the linked file's TOC is the disc's bytes at 0x0085919C.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_79A3A0.c
 *     disc: match: 64 bytes at 0x79A3A0, and its TOC entries at 0x8AC18C,
 *       and its file's TOC at 0x85919C
 *     disc: match: 60 bytes at 0x79A404, and its TOC entries at 0x8AC18C,
 *       and its file's TOC at 0x85919C
 *     disc: match: 60 bytes at 0x79A440, and its TOC entries at 0x8AC18C,
 *       and its file's TOC at 0x85919C
 *     disc: match: 88 bytes at 0x79A4D8, and its TOC entries at 0x8AC18C,
 *       and its file's TOC at 0x85919C
 *
 * The file
 * --------
 * The functions read their entries through a pointer to the file's own
 * TOC (`-mminimal-toc`, docs/ABI.md): the compiler writes the entries in
 * the order of their first use, function after function, and a function's
 * displacements count from the first.  So the functions are written in
 * one file, in the order of their addresses, from the first that reads
 * the file's TOC on, with every one that reads it between them;
 * `-ffunction-sections` puts each in a section of its own, which the gate
 * links at its address.  Written alone, a function after the first reads
 * its entries from the start of the file's TOC, and its displacements are
 * not the disc's.
 *
 * What the code does
 * ------------------
 * * `sub_79A3A0`.  It calls `sub_76238C`.
 * * `sub_79A404`.  It calls `sub_783A40`.
 * * `sub_79A440`.  It calls `sub_783A40`.
 * * `sub_79A4D8`.  It calls `sub_785934`. It tests `r0 != 0`: when it
 *   holds, it sets the result to `l0`; otherwise it sets the result to
 *   `1`. It returns an `unsigned char`.
 *
 * The TOC
 * -------
 * The functions read one entry of the TOC, at 0x008AC18C: the pointer to
 * the file's own TOC, 0x8000 past its start.  The compiler writes the
 * file's entries in a section of the file's own (`.toc1`), a global's
 * address on four bytes and a float on eight, its bits then four bytes of
 * zeros; the link places it at 0x0085919C, the `File TOC` line, and the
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

extern char g_10850610[];
extern void sub_76238C(int, char *, int, int);
extern char g_10850698[];
extern void sub_783A40(int, int, char *, int);
extern char g_1013712C[];
extern char *sub_785934(int, int, unsigned char *, int, char *);
void sub_79A3A0(int p0, int p1, int p2);
void sub_79A404(int p0);
void sub_79A440(int p0);
unsigned char sub_79A4D8(int p0);

void sub_79A3A0(int p0, int p1, int p2)
{
    sub_76238C(p0, g_10850610, p1, p2);
}

void sub_79A404(int p0)
{
    sub_783A40(p0, 5, g_10850698, -1);
}

void sub_79A440(int p0)
{
    sub_783A40(p0, 2, g_10850698, -1);
}

unsigned char sub_79A4D8(int p0)
{
    unsigned char l0;
    l0 = 0;
    char *r0 = sub_785934(p0, 6, &l0, 1, g_1013712C);
    unsigned char rv0;
    if (r0 != 0) {
        rv0 = l0;
    } else {
        rv0 = 1;
    }
    return rv0;
}
