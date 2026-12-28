/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Four functions of one source file: `sub_7ABCE4` calls `sub_7ABC2C`;
 * `sub_7ABCF8` calls `sub_7ABC2C`; `sub_7ABD18` calls `sub_7ABC2C`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_7ABC2C`
 * Address  : 0x007ABC2C
 * Extent   : 0x007ABC2C .. 0x007ABC40 (20 bytes, 5 instructions)
 * Symbol   : `sub_7ABCE4`
 * Address  : 0x007ABCE4
 * Extent   : 0x007ABCE4 .. 0x007ABCF8 (20 bytes, 5 instructions)
 * Symbol   : `sub_7ABCF8`
 * Address  : 0x007ABCF8
 * Extent   : 0x007ABCF8 .. 0x007ABD08 (16 bytes, 4 instructions)
 * Symbol   : `sub_7ABD18`
 * Address  : 0x007ABD18
 * Extent   : 0x007ABD18 .. 0x007ABD2C (20 bytes, 5 instructions)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 76 bytes of the
 *            four functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_7ABC2C.c
 *     disc: match: 20 bytes at 0x7ABC2C
 *     disc: match: 20 bytes at 0x7ABCE4
 *     disc: match: 16 bytes at 0x7ABCF8
 *     disc: match: 20 bytes at 0x7ABD18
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
 * * `sub_7ABC2C`.  It copies the 32-bit field at 0x0 of the object
 *   pointed to by the pointer at 0x4 of the object pointed to by the
 *   pointer at 0x0 of its first argument to the 32-bit field at 0x4 of
 *   the object its first argument points to.
 * * `sub_7ABCE4`.  It calls `sub_7ABC2C` and writes two fields.
 * * `sub_7ABCF8`.  It calls `sub_7ABC2C` and writes two fields.
 * * `sub_7ABD18`.  It calls `sub_7ABC2C` and writes two fields.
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

struct sub_7ABCE4_s0;
struct sub_7ABCE4_s1;
struct sub_7ABCF8_s0;
struct sub_7ABD18_s0;
struct sub_7ABD18_s1;
void sub_7ABC2C(char *p0);
void sub_7ABCE4(struct sub_7ABCE4_s0 *p0, struct sub_7ABCE4_s1 *p1);
void sub_7ABCF8(struct sub_7ABCF8_s0 *p0, unsigned int p1);
void sub_7ABD18(struct sub_7ABD18_s0 *p0, struct sub_7ABD18_s1 *p1);

void sub_7ABC2C(char *p0)
{
    char *v0 = *(char *const *)(char *)p0;
    char *v1 = *(char *const *)(v0 + 0x4);
    *(unsigned int *)((char *)p0 + 0x4) = *(const unsigned int *)v1;
}

struct sub_7ABCE4_s0 {
    unsigned int f_0;
    unsigned int f_4;
};
struct sub_7ABCE4_s1 {
    unsigned int f_0;
};


void sub_7ABCE4(struct sub_7ABCE4_s0 *p0, struct sub_7ABCE4_s1 *p1)
{
    p0->f_0 = p1->f_0;
    p0->f_4 = 0;
    sub_7ABC2C((char *)p0);
}

struct sub_7ABCF8_s0 {
    unsigned int f_0;
    unsigned int f_4;
};


void sub_7ABCF8(struct sub_7ABCF8_s0 *p0, unsigned int p1)
{
    p0->f_0 = p1;
    p0->f_4 = 0;
    sub_7ABC2C((char *)p0);
}

struct sub_7ABD18_s0 {
    unsigned int f_0;
    unsigned int f_4;
};
struct sub_7ABD18_s1 {
    unsigned int f_0;
};


void sub_7ABD18(struct sub_7ABD18_s0 *p0, struct sub_7ABD18_s1 *p1)
{
    p0->f_0 = p1->f_0;
    p0->f_4 = 0;
    sub_7ABC2C((char *)p0);
}
