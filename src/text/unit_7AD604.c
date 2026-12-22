/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Five functions of one source file, which keeps a TOC of its own: they
 * read its first entries.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_7AD604`
 * Address  : 0x007AD604
 * Extent   : 0x007AD604 .. 0x007AD624 (32 bytes, 8 instructions)
 * Symbol   : `sub_7AD624`
 * Address  : 0x007AD624
 * Extent   : 0x007AD624 .. 0x007AD644 (32 bytes, 8 instructions)
 * Symbol   : `sub_7AD644`
 * Address  : 0x007AD644
 * Extent   : 0x007AD644 .. 0x007AD65C (24 bytes, 6 instructions)
 * Symbol   : `sub_7AD65C`
 * Address  : 0x007AD65C
 * Extent   : 0x007AD65C .. 0x007AD674 (24 bytes, 6 instructions)
 * Symbol   : `sub_7AD674`
 * Address  : 0x007AD674
 * Extent   : 0x007AD674 .. 0x007AD6AC (56 bytes, 14 instructions)
 * Callee   : `sub_5A6678`, at 0x005A6678 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008AC1C4 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_1013F438`, at 0x1013F438 (disc)
 * File TOC : 0x008593F4 (disc), the file's own TOC (-mminimal-toc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -mminimal-toc -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 168 bytes of
 *            the five functions are reproduced at their addresses, the
 *            linked TOC entry holds what the disc's holds at 0x008AC1C4
 *            and the linked file's TOC is the disc's bytes at 0x008593F4.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_7AD604.c
 *     disc: match: 32 bytes at 0x7AD604, and its TOC entries at 0x8AC1C4,
 *       and its file's TOC at 0x8593F4
 *     disc: match: 32 bytes at 0x7AD624, and its TOC entries at 0x8AC1C4,
 *       and its file's TOC at 0x8593F4
 *     disc: match: 24 bytes at 0x7AD644, and its TOC entries at 0x8AC1C4,
 *       and its file's TOC at 0x8593F4
 *     disc: match: 24 bytes at 0x7AD65C, and its TOC entries at 0x8AC1C4,
 *       and its file's TOC at 0x8593F4
 *     disc: match: 56 bytes at 0x7AD674, and its TOC entries at 0x8AC1C4,
 *       and its file's TOC at 0x8593F4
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
 * * `sub_7AD604`.  It writes the address of the global `g_1013F438` into
 *   the 32-bit field at 0x0 of the object its first argument points to;
 *   it writes its second argument into the 32-bit field at 0x4 of the
 *   object its first argument points to; it writes its third argument
 *   into the 32-bit field at 0x8 of the object its first argument points
 *   to.
 * * `sub_7AD624`.  It writes the address of the global `g_1013F438` into
 *   the 32-bit field at 0x0 of the object its first argument points to;
 *   it writes its second argument into the 32-bit field at 0x4 of the
 *   object its first argument points to; it writes its third argument
 *   into the 32-bit field at 0x8 of the object its first argument points
 *   to.
 * * `sub_7AD644`.  It writes the address of the global `g_1013F438` into
 *   the 32-bit field at 0x0 of the object its first argument points to.
 * * `sub_7AD65C`.  It writes the address of the global `g_1013F438` into
 *   the 32-bit field at 0x0 of the object its first argument points to.
 * * `sub_7AD674`.  It calls `sub_5A6678` and writes one field.
 *
 * The TOC
 * -------
 * The functions read one entry of the TOC, at 0x008AC1C4: the pointer to
 * the file's own TOC, 0x8000 past its start.  The compiler writes the
 * file's entries in a section of the file's own (`.toc1`), a global's
 * address on four bytes and a float on eight, its bits then four bytes of
 * zeros; the link places it at 0x008593F4, the `File TOC` line, and the
 * gate compares the linked bytes of the entry and of the file's TOC with
 * the disc's.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  GCC 4.0.2, the compiler of the SDK's previous
 *   generation, is the file's: the same file compiled with GCC 4.1.1, the
 *   one of the game's own files, fails (docs/COMPILER.md, the second
 *   compiler; one of its five functions differs).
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

struct sub_7AD674_s0;
extern char g_1013F438[];
void sub_7AD604(char *p0, unsigned int p1, unsigned int p2);
void sub_7AD624(char *p0, unsigned int p1, unsigned int p2);
void sub_7AD644(char *p0);
void sub_7AD65C(char *p0);
void sub_7AD674(struct sub_7AD674_s0 *p0);

void sub_7AD604(char *p0, unsigned int p1, unsigned int p2)
{
    *(unsigned int *)(p0 + 0x8) = p2;
    *(unsigned int *)(p0 + 0x4) = p1;
    *(unsigned int *)p0 = g_1013F438;
}

void sub_7AD624(char *p0, unsigned int p1, unsigned int p2)
{
    *(unsigned int *)(p0 + 0x8) = p2;
    *(unsigned int *)(p0 + 0x4) = p1;
    *(unsigned int *)p0 = g_1013F438;
}

void sub_7AD644(char *p0)
{
    *(unsigned int *)p0 = g_1013F438;
}

void sub_7AD65C(char *p0)
{
    *(unsigned int *)p0 = g_1013F438;
}

struct sub_7AD674_s0 {
    unsigned int f_0;
};

extern void sub_5A6678(char *);

void sub_7AD674(struct sub_7AD674_s0 *p0)
{
    p0->f_0 = g_1013F438;
    sub_5A6678(p0);
}
