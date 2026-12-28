/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Six functions of one source file: `sub_76F390` calls `sub_76F2B8`;
 * `sub_76F3DC` calls `sub_76F2B8`; `sub_76F438` calls `sub_76F2B8`;
 * `sub_76F474` calls `sub_76F2B8`; `sub_76F4CC` calls `sub_76F2B8`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_76F2B8`
 * Address  : 0x0076F2B8
 * Extent   : 0x0076F2B8 .. 0x0076F2E8 (48 bytes, 12 instructions)
 * Symbol   : `sub_76F390`
 * Address  : 0x0076F390
 * Extent   : 0x0076F390 .. 0x0076F3DC (76 bytes, 19 instructions)
 * Symbol   : `sub_76F3DC`
 * Address  : 0x0076F3DC
 * Extent   : 0x0076F3DC .. 0x0076F438 (92 bytes, 23 instructions)
 * Symbol   : `sub_76F438`
 * Address  : 0x0076F438
 * Extent   : 0x0076F438 .. 0x0076F474 (60 bytes, 15 instructions)
 * Symbol   : `sub_76F474`
 * Address  : 0x0076F474
 * Extent   : 0x0076F474 .. 0x0076F4CC (88 bytes, 22 instructions)
 * Symbol   : `sub_76F4CC`
 * Address  : 0x0076F4CC
 * Extent   : 0x0076F4CC .. 0x0076F524 (88 bytes, 22 instructions)
 * Callee   : `sub_7AD6AC`, at 0x007AD6AC (disc)
 * Callee   : `sub_7AD78C`, at 0x007AD78C (disc)
 * Callee   : `sub_7AD85C`, at 0x007AD85C (disc)
 * Callee   : `sub_7AD910`, at 0x007AD910 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 452 bytes of
 *            the six functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_76F2B8.c
 *     disc: match: 48 bytes at 0x76F2B8
 *     disc: match: 76 bytes at 0x76F390
 *     disc: match: 92 bytes at 0x76F3DC
 *     disc: match: 60 bytes at 0x76F438
 *     disc: match: 88 bytes at 0x76F474
 *     disc: match: 88 bytes at 0x76F4CC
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
 * * `sub_76F2B8`.  It tests `(int)p1->f_0 == 0`: when it holds, it
 *   returns `p0->f_20c`; otherwise it tests again. It returns an
 *   `unsigned int`.
 * * `sub_76F390`.  It calls `sub_76F2B8` and `sub_7AD85C`.
 * * `sub_76F3DC`.  It calls `sub_76F2B8` and `sub_7AD78C`.
 * * `sub_76F438`.  It calls `sub_76F2B8` and `sub_7AD910`.
 * * `sub_76F474`.  It calls `sub_76F2B8` and `sub_7AD6AC`. It tests
 *   `r1 != 0`: when it holds, it returns a value; otherwise it returns
 *   `-1`. It returns an `unsigned int`.
 * * `sub_76F4CC`.  It calls `sub_76F2B8` and `sub_7AD6AC`. It tests
 *   `r1 != 0`: when it holds, it returns `q0`; otherwise it returns `0`.
 *   It returns a `char *`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  GCC 4.0.2, the compiler of the SDK's previous
 *   generation, is the file's: the same file compiled with GCC 4.1.1, the
 *   one of the game's own files, fails (docs/COMPILER.md, the second
 *   compiler; each of its functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A parameter `sub_76F390`, `sub_76F3DC`, `sub_76F438`,
 *   `sub_76F474` and `sub_76F4CC` hands unchanged to a routine of the
 *   file has the type of the routine's parameter: as an integer, the
 *   compiler would extend it at the call, which the disc does not do.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_76F2B8_s0;
struct sub_76F2B8_s1;
extern void sub_7AD85C(unsigned int, int, int);
extern void sub_7AD78C(unsigned int, int, int, int);
extern void sub_7AD910(unsigned int, int);
extern char *sub_7AD6AC(unsigned int, int, int);
unsigned int sub_76F2B8(struct sub_76F2B8_s0 *p0, struct sub_76F2B8_s1 *p1);
void sub_76F390(struct sub_76F2B8_s0 *p0,
                int p1,
                int p2,
                struct sub_76F2B8_s1 *p3);
void sub_76F3DC(struct sub_76F2B8_s0 *p0,
                int p1,
                int p2,
                int p3,
                struct sub_76F2B8_s1 *p4);
void sub_76F438(struct sub_76F2B8_s0 *p0, int p1, struct sub_76F2B8_s1 *p2);
unsigned int sub_76F474(struct sub_76F2B8_s0 *p0,
                        int p1,
                        struct sub_76F2B8_s1 *p2);
char *sub_76F4CC(struct sub_76F2B8_s0 *p0, int p1, struct sub_76F2B8_s1 *p2);

struct sub_76F2B8_s0 {
    char pad_0[0x20C];
    int f_20c;
    int f_210;
    int f_214;
};
struct sub_76F2B8_s1 {
    int f_0;
};

unsigned int sub_76F2B8(struct sub_76F2B8_s0 *p0, struct sub_76F2B8_s1 *p1)
{
    if ((int)p1->f_0 == 0) {
        return p0->f_20c;
    } else {
        if ((int)p1->f_0 != 1) {
            return p0->f_214;
        } else {
            return p0->f_210;
        }
    }
}

void sub_76F390(struct sub_76F2B8_s0 *p0,
                int p1,
                int p2,
                struct sub_76F2B8_s1 *p3)
{
    unsigned int r0 = sub_76F2B8(p0, p3);
    sub_7AD85C(r0, p1, p2);
}

void sub_76F3DC(struct sub_76F2B8_s0 *p0,
                int p1,
                int p2,
                int p3,
                struct sub_76F2B8_s1 *p4)
{
    unsigned int r0 = sub_76F2B8(p0, p4);
    sub_7AD78C(r0, p1, p2, p3);
}

void sub_76F438(struct sub_76F2B8_s0 *p0, int p1, struct sub_76F2B8_s1 *p2)
{
    unsigned int r0 = sub_76F2B8(p0, p2);
    sub_7AD910(r0, p1);
}

unsigned int sub_76F474(struct sub_76F2B8_s0 *p0,
                        int p1,
                        struct sub_76F2B8_s1 *p2)
{
    unsigned int r0 = sub_76F2B8(p0, p2);
    char *r1 = sub_7AD6AC(r0, p1, 0);
    if (r1 != 0) {
        return *(const unsigned int *)(r1 + 0x4);
    } else {
        return -1;
    }
}

char *sub_76F4CC(struct sub_76F2B8_s0 *p0, int p1, struct sub_76F2B8_s1 *p2)
{
    unsigned int r0 = sub_76F2B8(p0, p2);
    char *r1 = sub_7AD6AC(r0, p1, 0);
    if (r1 != 0) {
        char *q0 = r1 + 0x8;
        return q0;
    } else {
        return 0;
    }
}
