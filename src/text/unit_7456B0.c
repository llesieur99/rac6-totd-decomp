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
 * Symbol   : `sub_7456B0`
 * Address  : 0x007456B0
 * Extent   : 0x007456B0 .. 0x00745704 (84 bytes, 21 instructions)
 * Symbol   : `sub_745838`
 * Address  : 0x00745838
 * Extent   : 0x00745838 .. 0x00745884 (76 bytes, 19 instructions)
 * Callee   : `sub_784E48`, at 0x00784E48 (disc)
 * Callee   : `sub_78AA70`, at 0x0078AA70 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008AC0B4 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_1013712C`, at 0x1013712C (disc)
 * File TOC : 0x008570EC (disc), the file's own TOC (-mminimal-toc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 160 bytes of
 *            the two functions are reproduced at their addresses, the
 *            linked TOC entry holds what the disc's holds at 0x008AC0B4
 *            and the linked file's TOC is the disc's bytes at 0x008570EC.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_7456B0.c
 *     disc: match: 84 bytes at 0x7456B0, and its TOC entries at 0x8AC0B4,
 *       and its file's TOC at 0x8570EC
 *     disc: match: 76 bytes at 0x745838, and its TOC entries at 0x8AC0B4,
 *       and its file's TOC at 0x8570EC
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
 * * `sub_7456B0`.  It calls `sub_78AA70`.
 * * `sub_745838`.  It calls `sub_784E48` and passes it five arguments:
 *   the 32-bit field at 0x4 of its first argument; 11; the address of a
 *   local of its frame; 1; and the address of the global `g_1013712C`. It
 *   returns a local of its frame.
 *
 * The TOC
 * -------
 * The functions read one entry of the TOC, at 0x008AC0B4: the pointer to
 * the file's own TOC, 0x8000 past its start.  The compiler writes the
 * file's entries in a section of the file's own (`.toc1`), a global's
 * address on four bytes and a float on eight, its bits then four bytes of
 * zeros; the link places it at 0x008570EC, the `File TOC` line, and the
 * gate compares the linked bytes of the entry and of the file's TOC with
 * the disc's.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  GCC 4.0.2, the compiler of the SDK's previous
 *   generation, is the file's: the same file compiled with GCC 4.1.1, the
 *   one of the game's own files, fails (docs/COMPILER.md, the second
 *   compiler; both its functions differ).
 * * The level.  `-O1` is the file's: the same file at `-O2` fails (both
 *   its functions differ).
 * * The TOC.  `-mminimal-toc` is the file's: the same file without it
 *   fails (both its functions differ).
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

struct sub_7456B0_s0;
struct sub_7456B0_s1;
extern char g_1013712C[];
extern void sub_784E48(unsigned int, int, unsigned int *, int, char *);
void sub_7456B0(struct sub_7456B0_s0 *p0, struct sub_7456B0_s1 *p1);
int sub_745838(char *p0);

struct sub_7456B0_l0 {
    unsigned int f_0;
    char pad_4[12];
};

struct sub_7456B0_s0 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_7456B0_s1 {
    float f_0;
};

extern void sub_78AA70(unsigned int, struct sub_7456B0_l0 *);

void sub_7456B0(struct sub_7456B0_s0 *p0, struct sub_7456B0_s1 *p1)
{
    struct sub_7456B0_l0 l0;
    unsigned int v0 = p0->f_4;
    float v1 = p1->f_0;
    l0.f_0 = (int)(v1 * 1000.0f);
    sub_78AA70(v0, &l0);
}

int sub_745838(char *p0)
{
    unsigned int l0;
    sub_784E48(*(const unsigned int *)(p0 + 0x4), 0xB, &l0, 1, g_1013712C);
    return l0;
}
