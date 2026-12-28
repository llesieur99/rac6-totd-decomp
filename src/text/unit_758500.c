/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Five functions of one source file: `sub_75855C` calls `sub_758500`;
 * `sub_7585AC` calls `sub_75855C`; `sub_7585DC` calls `sub_75855C`;
 * `sub_7585EC` calls `sub_75855C`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_758500`
 * Address  : 0x00758500
 * Extent   : 0x00758500 .. 0x0075855C (92 bytes, 23 instructions)
 * Symbol   : `sub_75855C`
 * Address  : 0x0075855C
 * Extent   : 0x0075855C .. 0x007585AC (80 bytes, 20 instructions)
 * Symbol   : `sub_7585AC`
 * Address  : 0x007585AC
 * Extent   : 0x007585AC .. 0x007585DC (48 bytes, 12 instructions)
 * Symbol   : `sub_7585DC`
 * Address  : 0x007585DC
 * Extent   : 0x007585DC .. 0x007585EC (16 bytes, 4 instructions)
 * Symbol   : `sub_7585EC`
 * Address  : 0x007585EC
 * Extent   : 0x007585EC .. 0x007585FC (16 bytes, 4 instructions)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -mminimal-toc -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 252 bytes of
 *            the five functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_758500.c
 *     disc: match: 92 bytes at 0x758500
 *     disc: match: 80 bytes at 0x75855C
 *     disc: match: 48 bytes at 0x7585AC
 *     disc: match: 16 bytes at 0x7585DC
 *     disc: match: 16 bytes at 0x7585EC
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
 * * `sub_758500`.  It tests `v0 != 0`: when it holds, it calls a function
 *   through a pointer.
 * * `sub_75855C`.  It calls `sub_758500`, writes four fields and returns
 *   `p0`. It returns a `char *`.
 * * `sub_7585AC`.  It calls `sub_75855C` and returns `p0`. It returns a
 *   `struct sub_75855C_s0 *`.
 * * `sub_7585DC`.  It calls `sub_75855C` and writes two fields.
 * * `sub_7585EC`.  It calls `sub_75855C` and writes two fields.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  GCC 4.0.2, the compiler of the SDK's previous
 *   generation, is the file's: the same file compiled with GCC 4.1.1, the
 *   one of the game's own files, fails (docs/COMPILER.md, the second
 *   compiler; each of its functions differs).
 * * The TOC.  `-mminimal-toc` is the file's: the same file without it
 *   fails (one of its five functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The order of the stores.  `sub_7585DC` and `sub_7585EC` writes stores
 *   in another order than the code: the compiler's scheduler moves
 *   stores, and the source writes them in an order that gives the retail
 *   one, which need not be the authors' order.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A parameter `sub_7585AC`, `sub_7585DC` and `sub_7585EC`
 *   hands unchanged to a routine of the file has the type of the
 *   routine's parameter: as an integer, the compiler would extend it at
 *   the call, which the disc does not do.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_75855C_s0;
struct sub_75855C_s1;
struct sub_7585DC_s0;
struct sub_7585EC_s0;
void sub_758500(char *p0);
char *sub_75855C(struct sub_75855C_s0 *p0, struct sub_75855C_s1 *p1);
struct sub_75855C_s0 *sub_7585AC(struct sub_75855C_s0 *p0,
                                 struct sub_75855C_s1 *p1);
void sub_7585DC(struct sub_7585DC_s0 *p0, struct sub_75855C_s1 *p1);
void sub_7585EC(struct sub_7585EC_s0 *p0, struct sub_75855C_s1 *p1);

void sub_758500(char *p0)
{
    char *v0 = *(char *const *)((char *)p0 + 0x4);
    if (v0 != 0) {
        char *v1 = *(char *const *)v0;
        char *v2 = *(char *const *)(v1 + 0x8);
        ((void (*)(char *, int, char *))v2)(v0,
         (int)*(const unsigned int *)((char *)p0 + 0x8),
         (char *)p0);
    }
}

struct sub_75855C_s0 {
    unsigned char f_0;
    unsigned char f_1;
    unsigned char f_2;
    unsigned char f_3;
};
struct sub_75855C_s1 {
    unsigned char f_0;
    unsigned char f_1;
    unsigned char f_2;
    unsigned char f_3;
};


char *sub_75855C(struct sub_75855C_s0 *p0, struct sub_75855C_s1 *p1)
{
    unsigned char v0 = p1->f_3;
    unsigned char v1 = p1->f_1;
    unsigned char v2 = p1->f_0;
    unsigned char v3 = p1->f_2;
    p0->f_0 = v2;
    p0->f_1 = v1;
    p0->f_2 = v3;
    p0->f_3 = v0;
    sub_758500((char *)p0);
    return p0;
}

struct sub_75855C_s0 *sub_7585AC(struct sub_75855C_s0 *p0,
                                 struct sub_75855C_s1 *p1)
{
    sub_75855C(p0, p1);
    return p0;
}

struct sub_7585DC_s0 {
    char pad_0[0x4];
    unsigned int f_4;
    unsigned int f_8;
};


void sub_7585DC(struct sub_7585DC_s0 *p0, struct sub_75855C_s1 *p1)
{
    p0->f_4 = 0;
    p0->f_8 = 0;
    sub_75855C((struct sub_75855C_s0 *)p0, p1);
}

struct sub_7585EC_s0 {
    char pad_0[0x4];
    unsigned int f_4;
    unsigned int f_8;
};


void sub_7585EC(struct sub_7585EC_s0 *p0, struct sub_75855C_s1 *p1)
{
    p0->f_4 = 0;
    p0->f_8 = 0;
    sub_75855C((struct sub_75855C_s0 *)p0, p1);
}
