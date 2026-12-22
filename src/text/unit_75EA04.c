/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Five functions of one source file: `sub_75EB88` calls `sub_75EA04`;
 * `sub_75EBC4` calls `sub_75EA04`; `sub_75EF8C` calls `sub_75EA04`;
 * `sub_75EFE0` calls `sub_75EA04`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_75EA04`
 * Address  : 0x0075EA04
 * Extent   : 0x0075EA04 .. 0x0075EA60 (92 bytes, 23 instructions)
 * Symbol   : `sub_75EB88`
 * Address  : 0x0075EB88
 * Extent   : 0x0075EB88 .. 0x0075EBC4 (60 bytes, 15 instructions)
 * Symbol   : `sub_75EBC4`
 * Address  : 0x0075EBC4
 * Extent   : 0x0075EBC4 .. 0x0075EC0C (72 bytes, 18 instructions)
 * Symbol   : `sub_75EF8C`
 * Address  : 0x0075EF8C
 * Extent   : 0x0075EF8C .. 0x0075EFE0 (84 bytes, 21 instructions)
 * Symbol   : `sub_75EFE0`
 * Address  : 0x0075EFE0
 * Extent   : 0x0075EFE0 .. 0x0075F034 (84 bytes, 21 instructions)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -mminimal-toc -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 392 bytes of
 *            the five functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_75EA04.c
 *     disc: match: 92 bytes at 0x75EA04
 *     disc: match: 60 bytes at 0x75EB88
 *     disc: match: 72 bytes at 0x75EBC4
 *     disc: match: 84 bytes at 0x75EF8C
 *     disc: match: 84 bytes at 0x75EFE0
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
 * * `sub_75EA04`.  It tests `v0 != 0`: when it holds, it calls a function
 *   through a pointer.
 * * `sub_75EB88`.  It calls `sub_75EA04`, writes three fields and returns
 *   `p0`. It returns a `char *`.
 * * `sub_75EBC4`.  It calls `sub_75EA04`, writes three fields and returns
 *   `p0`. It returns a `char *`.
 * * `sub_75EF8C`.  It calls `sub_75EA04`, writes three fields and returns
 *   `p0`. It returns a `char *`.
 * * `sub_75EFE0`.  It calls `sub_75EA04`, writes three fields and returns
 *   `p0`. It returns a `char *`.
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
 * * The order of the stores.  `sub_75EF8C` and `sub_75EFE0` writes stores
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

struct sub_75EB88_s0;
struct sub_75EBC4_s0;
struct sub_75EBC4_s1;
struct sub_75EF8C_s0;
struct sub_75EFE0_s0;
void sub_75EA04(char *p0);
char *sub_75EB88(struct sub_75EB88_s0 *p0, float f0, float f1, float f2);
char *sub_75EBC4(struct sub_75EBC4_s0 *p0, struct sub_75EBC4_s1 *p1);
char *sub_75EF8C(struct sub_75EF8C_s0 *p0, float f0);
char *sub_75EFE0(struct sub_75EFE0_s0 *p0, float f0);

void sub_75EA04(char *p0)
{
    char *v0 = *(char *const *)((char *)p0 + 0xC);
    if (v0 != 0) {
        char *v1 = *(char *const *)v0;
        char *v2 = *(char *const *)(v1 + 0x8);
        ((void (*)(char *, int, char *))v2)(v0,
         (int)*(const unsigned int *)((char *)p0 + 0x10),
         (char *)p0);
    }
}

struct sub_75EB88_s0 {
    float f_0;
    float f_4;
    float f_8;
};


char *sub_75EB88(struct sub_75EB88_s0 *p0, float f0, float f1, float f2)
{
    p0->f_0 = f0;
    p0->f_4 = f1;
    p0->f_8 = f2;
    sub_75EA04((char *)p0);
    return p0;
}

struct sub_75EBC4_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_75EBC4_s1 {
    float f_0;
    float f_4;
    float f_8;
};


char *sub_75EBC4(struct sub_75EBC4_s0 *p0, struct sub_75EBC4_s1 *p1)
{
    p0->f_0 = p1->f_0;
    p0->f_4 = p1->f_4;
    p0->f_8 = p1->f_8;
    sub_75EA04((char *)p0);
    return p0;
}

struct sub_75EF8C_s0 {
    float f_0;
    float f_4;
    float f_8;
};


char *sub_75EF8C(struct sub_75EF8C_s0 *p0, float f0)
{
    p0->f_0 = (p0->f_0 * f0);
    p0->f_4 = (f0 * p0->f_4);
    p0->f_8 = (f0 * p0->f_8);
    sub_75EA04((char *)p0);
    return p0;
}

struct sub_75EFE0_s0 {
    float f_0;
    float f_4;
    float f_8;
};


char *sub_75EFE0(struct sub_75EFE0_s0 *p0, float f0)
{
    p0->f_0 = (p0->f_0 / f0);
    p0->f_4 = (p0->f_4 / f0);
    p0->f_8 = (p0->f_8 / f0);
    sub_75EA04((char *)p0);
    return p0;
}
