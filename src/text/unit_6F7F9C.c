/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_6F80FC` calls `sub_6F7F9C`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_6F7F9C`
 * Address  : 0x006F7F9C
 * Extent   : 0x006F7F9C .. 0x006F7FE4 (72 bytes, 18 instructions)
 * Symbol   : `sub_6F80FC`
 * Address  : 0x006F80FC
 * Extent   : 0x006F80FC .. 0x006F8158 (92 bytes, 23 instructions)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008AB9C4, 0x008AB9D8, 0x008AB9DC, 0x008AB9E0,
 *            0x008AB9E4 (disc),
 *            the slots of the five TOC entries the file reads
 * Global   : `g_107349D8`, at 0x107349D8 (disc)
 * Global   : `g_10846D54`, at 0x10846D54 (disc)
 * Global   : `g_10846D58`, at 0x10846D58 (disc)
 * Global   : `g_10846D5C`, at 0x10846D5C (disc)
 * Global   : `g_1088BF10`, at 0x1088BF10 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 164 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_6F7F9C.c
 *     disc: match: 72 bytes at 0x6F7F9C, and its TOC entries at 0x8AB9C4,
 *       0x8AB9D8, 0x8AB9DC, 0x8AB9E0, 0x8AB9E4
 *     disc: match: 92 bytes at 0x6F80FC, and its TOC entries at 0x8AB9C4,
 *       0x8AB9D8, 0x8AB9DC, 0x8AB9E0, 0x8AB9E4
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
 * * `sub_6F7F9C`.  It calls a function through a pointer.
 * * `sub_6F80FC`.  It tests `v0 != 0`: when it holds, it calls
 *   `sub_6F7F9C` and writes one field. It writes two fields.
 *
 * The TOC
 * -------
 * The functions read five entries of the TOC; they do not follow each
 * other.  The compiler writes a file's entries in the order of their
 * first use, function after function, so other functions of the game's
 * file read the entries between them first.  The gate compiles the file
 * to the compiler's assembly, gives each entry a section of its own and
 * places it at the slot whose entry holds the same value on the disc, and
 * compares the linked entries with the disc's; each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  GCC 4.0.2, the compiler of the SDK's previous
 *   generation, is the file's: the same file compiled with GCC 4.1.1, the
 *   one of the game's own files, fails (docs/COMPILER.md, the second
 *   compiler; both its functions differ).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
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

struct sub_6F7F9C_s0;
struct sub_6F7F9C_s1;
extern char g_10846D54[];
extern char g_10846D58[];
extern char g_10846D5C[];
extern char g_1088BF10[];
void sub_6F7F9C(char *p0);
void sub_6F80FC(void);

struct sub_6F7F9C_s0 {
    unsigned int f_0;
};
struct sub_6F7F9C_s1 {
    char *f_0;
};

extern struct sub_6F7F9C_s1 g_107349D8[];

void sub_6F7F9C(char *p0)
{
    struct sub_6F7F9C_s0 *q0 = (struct sub_6F7F9C_s0 *)((char *)p0 - 0x4);
    char *v0 = g_107349D8->f_0;
    ((void (*)(unsigned int))v0)(q0->f_0);
}

void sub_6F80FC(void)
{
    char *v0 = *(char *const *)g_10846D58;
    if (v0 != 0) {
        sub_6F7F9C(v0);
        *(unsigned int *)g_10846D58 = 0;
    }
    *(unsigned int *)g_10846D54 = g_1088BF10;
    *(unsigned int *)g_10846D5C = 0;
}
