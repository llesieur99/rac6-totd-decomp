/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_7736A8` calls `sub_771F44`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_771F44`
 * Address  : 0x00771F44
 * Extent   : 0x00771F44 .. 0x00771FB4 (112 bytes, 28 instructions)
 * Symbol   : `sub_7736A8`
 * Address  : 0x007736A8
 * Extent   : 0x007736A8 .. 0x007736D0 (40 bytes, 10 instructions)
 * Callee   : `sub_769C74`, at 0x00769C74 (disc)
 * Callee   : `sub_76F188`, at 0x0076F188 (disc)
 * Callee   : `sub_77197C`, at 0x0077197C (disc)
 * Callee   : `sub_773FB0`, at 0x00773FB0 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -mminimal-toc -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 152 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_771F44.c
 *     disc: match: 112 bytes at 0x771F44
 *     disc: match: 40 bytes at 0x7736A8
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
 * * `sub_771F44`.  It calls `sub_76F188` and `sub_769C74` and
 *   `sub_773FB0` and `sub_77197C` and returns `0`. It returns an `int`.
 * * `sub_7736A8`.  It calls `sub_771F44` and returns `1`. It returns an
 *   `int`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  GCC 4.0.2, the compiler of the SDK's previous
 *   generation, is the file's: the same file compiled with GCC 4.1.1, the
 *   one of the game's own files, fails (docs/COMPILER.md, the second
 *   compiler; both its functions differ).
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

struct sub_771F44_s0;
struct sub_7736A8_s0;
int sub_771F44(struct sub_771F44_s0 *p0);
int sub_7736A8(int p0, struct sub_7736A8_s0 *p1);

struct sub_771F44_s0 {
    unsigned int f_0;
    char pad_4[0x4];
    unsigned int f_8;
};

extern int sub_769C74(unsigned int);
extern char *sub_76F188(unsigned int);
extern void sub_77197C(char *);
extern void sub_773FB0(char *, int);

int sub_771F44(struct sub_771F44_s0 *p0)
{
    char *r0 = sub_76F188(p0->f_8);
    int r1 = sub_769C74(p0->f_0);
    char *q0 = r0 + 0xC;
    sub_773FB0(q0, r1);
    sub_77197C(r0);
    return 0;
}

struct sub_7736A8_s0 {
    char pad_0[0x4];
    unsigned int f_4;
};


int sub_7736A8(int p0, struct sub_7736A8_s0 *p1)
{
    sub_771F44(p1->f_4);
    return 1;
}
