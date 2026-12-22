/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file, which keeps a TOC of its own: they
 * read its first entries.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_7AD924`
 * Address  : 0x007AD924
 * Extent   : 0x007AD924 .. 0x007AD964 (64 bytes, 16 instructions)
 * Symbol   : `sub_7AD964`
 * Address  : 0x007AD964
 * Extent   : 0x007AD964 .. 0x007AD9A4 (64 bytes, 16 instructions)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008AC1C8 (disc), the first of the TOC entries the file
 *            reads
 * File TOC : 0x008593FC (disc), the file's own TOC (-mminimal-toc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -mminimal-toc -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 128 bytes of
 *            the two functions are reproduced at their addresses, the
 *            linked TOC entry holds what the disc's holds at 0x008AC1C8
 *            and the linked file's TOC is the disc's bytes at 0x008593FC.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_7AD924.c
 *     disc: match: 64 bytes at 0x7AD924, and its TOC entries at 0x8AC1C8,
 *       and its file's TOC at 0x8593FC
 *     disc: match: 64 bytes at 0x7AD964, and its TOC entries at 0x8AC1C8,
 *       and its file's TOC at 0x8593FC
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
 * * `sub_7AD924`.  It writes eight fields.
 * * `sub_7AD964`.  It writes eight fields.
 *
 * The TOC
 * -------
 * The functions read one entry of the TOC, at 0x008AC1C8: the pointer to
 * the file's own TOC, 0x8000 past its start.  The compiler writes the
 * file's entries in a section of the file's own (`.toc1`), a global's
 * address on four bytes and a float on eight, its bits then four bytes of
 * zeros; the link places it at 0x008593FC, the `File TOC` line, and the
 * gate compares the linked bytes of the entry and of the file's TOC with
 * the disc's.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  GCC 4.0.2, the compiler of the SDK's previous
 *   generation, is the file's: the same file compiled with GCC 4.1.1, the
 *   one of the game's own files, fails (docs/COMPILER.md, the second
 *   compiler; both its functions differ).
 * * The TOC.  `-mminimal-toc` is the file's: the same file without it
 *   fails (both its functions differ).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The order of the stores.  `sub_7AD924` and `sub_7AD964` writes stores
 *   in another order than the code: the compiler's scheduler moves
 *   stores, and the source writes them in an order that gives the retail
 *   one, which need not be the authors' order.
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

struct sub_7AD924_s0;
struct sub_7AD924_s1;
struct sub_7AD964_s0;
struct sub_7AD964_s1;
void sub_7AD924(struct sub_7AD924_s0 *p0,
                struct sub_7AD924_s1 *p1,
                unsigned int p2,
                unsigned char p3);
void sub_7AD964(struct sub_7AD964_s0 *p0,
                struct sub_7AD964_s1 *p1,
                unsigned int p2,
                unsigned char p3);

struct sub_7AD924_s0 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned char f_8;
    char pad_9[0x3];
    float f_c;
    unsigned int f_10;
    unsigned char f_14;
    char pad_15[0x3];
    unsigned int f_18;
    unsigned char f_1c;
};
struct sub_7AD924_s1 {
    unsigned int f_0;
};

void sub_7AD924(struct sub_7AD924_s0 *p0,
                struct sub_7AD924_s1 *p1,
                unsigned int p2,
                unsigned char p3)
{
    p0->f_0 = p1->f_0;
    p0->f_4 = p2;
    p0->f_8 = p3;
    p0->f_c = 1.0f;
    p0->f_10 = 0;
    p0->f_14 = 0;
    p0->f_18 = 0;
    p0->f_1c = 1;
}

struct sub_7AD964_s0 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned char f_8;
    char pad_9[0x3];
    float f_c;
    unsigned int f_10;
    unsigned char f_14;
    char pad_15[0x3];
    unsigned int f_18;
    unsigned char f_1c;
};
struct sub_7AD964_s1 {
    unsigned int f_0;
};

void sub_7AD964(struct sub_7AD964_s0 *p0,
                struct sub_7AD964_s1 *p1,
                unsigned int p2,
                unsigned char p3)
{
    p0->f_0 = p1->f_0;
    p0->f_4 = p2;
    p0->f_8 = p3;
    p0->f_c = 1.0f;
    p0->f_10 = 0;
    p0->f_14 = 0;
    p0->f_18 = 0;
    p0->f_1c = 1;
}
