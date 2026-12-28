/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_7430EC` calls `sub_7430BC`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_7430BC`
 * Address  : 0x007430BC
 * Extent   : 0x007430BC .. 0x007430EC (48 bytes, 12 instructions)
 * Symbol   : `sub_7430EC`
 * Address  : 0x007430EC
 * Extent   : 0x007430EC .. 0x00743150 (100 bytes, 25 instructions)
 * Callee   : `sub_668698`, at 0x00668698 (disc)
 * Callee   : `sub_6690D0`, at 0x006690D0 (disc)
 * Callee   : `sub_745180`, at 0x00745180 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 148 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_7430BC.c
 *     disc: match: 48 bytes at 0x7430BC
 *     disc: match: 100 bytes at 0x7430EC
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
 * * `sub_7430BC`.  It calls `sub_668698`.
 * * `sub_7430EC`.  It calls `sub_6690D0` and `sub_745180` and
 *   `sub_7430BC` and returns `p0`. It returns an `int`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  GCC 4.0.2, the compiler of the SDK's previous
 *   generation, is the file's: the same file compiled with GCC 4.1.1, the
 *   one of the game's own files, fails (docs/COMPILER.md, the second
 *   compiler; one of its two functions differs).
 * * The level.  `-O1` is the file's: the same file at `-O2` fails (both
 *   its functions differ).
 * * The TOC.  `-mminimal-toc` is the file's: the same file without it
 *   fails (one of its two functions differs).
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

struct sub_7430BC_s0;
struct sub_7430EC_s0;
void sub_7430BC(struct sub_7430BC_s0 *p0, int p1);
int sub_7430EC(int p0, struct sub_7430EC_s0 *p1);

struct sub_7430BC_s0 {
    unsigned int f_0;
};

extern void sub_668698(unsigned int, int);

void sub_7430BC(struct sub_7430BC_s0 *p0, int p1)
{
    sub_668698(p0->f_0, (int)(~p1));
}

struct sub_7430EC_s0 {
    unsigned int f_0;
};

extern void sub_6690D0(unsigned int);
extern void sub_745180(int, char *, int);

int sub_7430EC(int p0, struct sub_7430EC_s0 *p1)
{
    sub_6690D0(p1->f_0);
    sub_745180(p0, p1, -1);
    sub_7430BC((struct sub_7430BC_s0 *)p1, 1);
    return p0;
}
