/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_2794A0` calls `sub_276DE8`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_276DE8`
 * Address  : 0x00276DE8
 * Extent   : 0x00276DE8 .. 0x00276E18 (48 bytes, 12 instructions)
 * Symbol   : `sub_2794A0`
 * Address  : 0x002794A0
 * Extent   : 0x002794A0 .. 0x00279500 (96 bytes, 24 instructions)
 * Callee   : `sub_250BF8`, at 0x00250BF8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00898F40, 0x00898FFC, 0x00899000 (disc),
 *            the slots of the three TOC entries the file reads
 * Global   : `g_10675540`, at 0x10675540 (disc)
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 144 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_276DE8.c
 *     disc: match: 48 bytes at 0x276DE8, and its TOC entries at 0x898F40,
 *       0x898FFC, 0x899000
 *     disc: match: 96 bytes at 0x2794A0, and its TOC entries at 0x898F40,
 *       0x898FFC, 0x899000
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
 * * `sub_276DE8`.  It tests `*(const unsigned int *)p0 != -1`: when it
 *   holds, it returns a value; otherwise it returns `0`. It returns an
 *   `unsigned int`.
 * * `sub_2794A0`.  It calls `sub_276DE8` and passes it the address of its
 *   first argument. It then calls `sub_250BF8` and passes it five
 *   arguments: 0; 0x48F; the address 0x30 bytes into the result of the
 *   first call; the address of the global `g_10675540`; and the float
 *   constant 1.0. It writes the result of the first call into the 32-bit
 *   field at 0x20 of the object pointed to by the pointer at 0x40 of the
 *   object the second call returns.
 *
 * The TOC
 * -------
 * The functions read three entries of the TOC; they do not follow each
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
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (both its functions differ).
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (one of its two functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A pointer parameter of `sub_276DE8` has the type its
 *   callers give it, which its code reads only through a cast, as bytes
 *   or as the one field of a structure: converted to another pointer type
 *   at the call, the address of a local would be extended again, which
 *   the disc does not do.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

extern char g_10723AC0[];
extern char g_10675540[];
extern char *sub_250BF8(int, int, char *, char *, float);
unsigned int sub_276DE8(unsigned int *p0);
void sub_2794A0(unsigned int p0);

unsigned int sub_276DE8(unsigned int *p0)
{
    if (*(const unsigned int *)p0 != -1) {
        return ((*(const unsigned int *)p0 * 0x90)
                + *(const unsigned int *)g_10723AC0);
    } else {
        return 0;
    }
}

void sub_2794A0(unsigned int p0)
{
    unsigned int r0 = sub_276DE8(&p0);
    char *q0 = r0 + 0x30;
    char *r1 = sub_250BF8(0, 0x48F, q0, g_10675540, 1.0f);
    char *v0 = *(char *const *)(r1 + 0x40);
    *(unsigned int *)(v0 + 0x20) = r0;
}
