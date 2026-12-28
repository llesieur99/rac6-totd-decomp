/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_6D6038` calls `sub_6D5F88`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_6D5F88`
 * Address  : 0x006D5F88
 * Extent   : 0x006D5F88 .. 0x006D6038 (176 bytes, 44 instructions)
 * Symbol   : `sub_6D6038`
 * Address  : 0x006D6038
 * Extent   : 0x006D6038 .. 0x006D6040 (8 bytes, 2 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 184 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_6D5F88.c
 *     disc: match: 176 bytes at 0x6D5F88
 *     disc: match: 8 bytes at 0x6D6038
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
 * * `sub_6D5F88`.  It tests `((char *)p0->f_8 + 0x8) > p0->f_4`: when it
 *   holds, it calls a function through a pointer and tests again. It
 *   writes three fields.
 * * `sub_6D6038`.  It calls `sub_6D5F88` and passes it three arguments:
 *   its first argument; its second argument; and 0.
 *
 * What is still a hypothesis
 * --------------------------
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A parameter `sub_6D6038` hands unchanged to a routine of
 *   the file has the type of the routine's parameter: as an integer, the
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

struct sub_6D5F88_s0;
struct sub_6D5F88_s1;
void sub_6D5F88(struct sub_6D5F88_s1 *p0, int p1, char *p2);
void sub_6D6038(struct sub_6D5F88_s1 *p0, int p1);

struct sub_6D5F88_s0 {
    unsigned int f_0;
    unsigned int f_4;
};
struct sub_6D5F88_s1 {
    char pad_0[0x4];
    unsigned int f_4;
    struct sub_6D5F88_s0 *f_8;
    char *f_c;
};

void sub_6D5F88(struct sub_6D5F88_s1 *p0, int p1, char *p2)
{
    if (((char *)p0->f_8 + 0x8) > p0->f_4) {
        char *v0 = p0->f_c;
        int r0 = ((int (*)(char *, int))v0)(p0, 2);
        if (r0 != 0) {
            return;
        }
    }
    struct sub_6D5F88_s0 *v1 = p0->f_8;
    v1->f_0 = 0x408E4;
    v1->f_4 = ((unsigned int)(p2 + 0x1) | p1);
    p0->f_8 = ((char *)v1 + 0x8);
}

void sub_6D6038(struct sub_6D5F88_s1 *p0, int p1)
{
    sub_6D5F88(p0, p1, 0);
}
