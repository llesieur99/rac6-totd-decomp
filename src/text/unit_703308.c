/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_703388` calls `sub_703308`;
 * `sub_703398` calls `sub_703308`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_703308`
 * Address  : 0x00703308
 * Extent   : 0x00703308 .. 0x00703388 (128 bytes, 32 instructions)
 * Symbol   : `sub_703388`
 * Address  : 0x00703388
 * Extent   : 0x00703388 .. 0x00703398 (16 bytes, 4 instructions)
 * Symbol   : `sub_703398`
 * Address  : 0x00703398
 * Extent   : 0x00703398 .. 0x007033A8 (16 bytes, 4 instructions)
 * Callee   : `sub_7E6EC0`, at 0x007E6EC0 (disc)
 * Callee   : `sub_7E7268`, at 0x007E7268 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008ABC34, 0x008ABC38 (disc),
 *            the slots of the two TOC entries the file reads
 * Global   : `g_1084DD80`, at 0x1084DD80 (disc)
 * Global   : `g_1084DD88`, at 0x1084DD88 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 160 bytes of
 *            the three functions are reproduced at their addresses, and
 *            the linked TOC entries hold what the disc's hold at their
 *            slots.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_703308.c
 *     disc: match: 128 bytes at 0x703308, and its TOC entries at 0x8ABC34,
 *       0x8ABC38
 *     disc: match: 16 bytes at 0x703388, and its TOC entries at 0x8ABC34,
 *       0x8ABC38
 *     disc: match: 16 bytes at 0x703398, and its TOC entries at 0x8ABC34,
 *       0x8ABC38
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
 * * `sub_703308`.  It tests `p1 == 0xFFFF`: when it holds, it tests
 *   again.
 * * `sub_703388`.  It calls `sub_703308` and passes it two arguments: 1
 *   and -1.
 * * `sub_703398`.  It calls `sub_703308` and passes it two arguments: 0
 *   and -1.
 *
 * The TOC
 * -------
 * The functions read two entries of the TOC; they follow each other, but
 * the code first reads them in another order than the disc lays them.
 * The compiler writes a file's entries in the order of their first use,
 * function after function, so another function of the game's file reads
 * one of them first, or the compiler's order of their first use is not
 * the code's.  The gate compiles the file to the compiler's assembly,
 * gives each entry a section of its own and places it at the slot whose
 * entry holds the same value on the disc, and compares the linked entries
 * with the disc's; each one holds the address of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  GCC 4.0.2, the compiler of the SDK's previous
 *   generation, is the file's: the same file compiled with GCC 4.1.1, the
 *   one of the game's own files, fails (docs/COMPILER.md, the second
 *   compiler; each of its functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.  The disc lays the
 *   file's TOC entries in another order than the one in which its code
 *   first reads them; what put them in that order - another function of
 *   the game's file, or the compiler's order of their first use - is not
 *   known, and the gate places each at its slot.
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

extern char g_1084DD80[];
extern char g_1084DD88[];
extern void sub_7E6EC0(char *);
extern void sub_7E7268(char *);
void sub_703308(unsigned char p0, int p1);
void sub_703388(void);
void sub_703398(void);

void sub_703308(unsigned char p0, int p1)
{
    if (p1 == 0xFFFF) {
        if (p0 == 1) {
            sub_7E6EC0(g_1084DD88);
            sub_7E6EC0(g_1084DD80);
        }
        if (p0 == 0) {
            sub_7E7268(g_1084DD80);
            sub_7E7268(g_1084DD88);
        }
    }
}

void sub_703388(void)
{
    sub_703308(1, (unsigned short)-1);
}

void sub_703398(void)
{
    sub_703308(0, (unsigned short)-1);
}
