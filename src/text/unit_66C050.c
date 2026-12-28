/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_66C138` calls `sub_66C050`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_66C050`
 * Address  : 0x0066C050
 * Extent   : 0x0066C050 .. 0x0066C138 (232 bytes, 58 instructions)
 * Symbol   : `sub_66C138`
 * Address  : 0x0066C138
 * Extent   : 0x0066C138 .. 0x0066C1E8 (176 bytes, 44 instructions)
 * Callee   : `sub_668680`, at 0x00668680 (disc)
 * Callee   : `sub_668698`, at 0x00668698 (disc)
 * Callee   : `sub_669090`, at 0x00669090 (disc)
 * Callee   : `sub_669F58`, at 0x00669F58 (disc)
 * Callee   : `sub_66A160`, at 0x0066A160 (disc)
 * Callee   : `sub_66A408`, at 0x0066A408 (disc)
 * Callee   : `sub_66A940`, at 0x0066A940 (disc)
 * Callee   : `sub_66AB40`, at 0x0066AB40 (disc)
 * Callee   : `sub_66B738`, at 0x0066B738 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 408 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_66C050.c
 *     disc: match: 232 bytes at 0x66C050
 *     disc: match: 176 bytes at 0x66C138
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
 * * `sub_66C050`.  It calls `sub_66A940`. It tests `r0 == 0`: when it
 *   holds, it returns `0`; otherwise it calls `sub_66B738` and
 *   `sub_669F58` and `sub_66AB40` and tests again. It returns an `int`.
 * * `sub_66C138`.  It tests `(p1 + 0x270F) <= 0x270F`: when it holds, it
 *   calls `sub_668680`. It calls `sub_66C050`. It tests `r1 != 0`: when
 *   it holds, it calls `sub_66A160` and `sub_669090` and returns `1`;
 *   otherwise it returns `0`. It returns an `int`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (both its functions differ).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A parameter `sub_66C050` and `sub_66C138` hands unchanged
 *   to a routine of the file has the type of the routine's parameter: as
 *   an integer, the compiler would extend it at the call, which the disc
 *   does not do.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

extern void sub_668698(void *, int);
extern void sub_669F58(void *, int);
extern void sub_66A408(void *, int);
extern int sub_66A940(void *);
extern int sub_66AB40(void *, int);
extern void sub_66B738(void *, char *);
extern int sub_668680(char *);
extern void sub_669090(char *, int, int);
extern void sub_66A160(char *, int);
int sub_66C050(void *p0, int p1, char *p2);
int sub_66C138(char *p0, unsigned int p1, char *p2);

int sub_66C050(void *p0, int p1, char *p2)
{
    int r0 = sub_66A940(p0);
    if (r0 == 0) {
        return 0;
    } else {
        sub_66B738(p0, p2);
        sub_669F58(p0, -2);
        int r3 = sub_66AB40(p0, -1);
        if (r3 == 0) {
            sub_668698(p0, -3);
            return 0;
        } else {
            sub_66A408(p0, -2);
            return 1;
        }
    }
}

int sub_66C138(char *p0, unsigned int p1, char *p2)
{
    if ((p1 + 0x270F) <= 0x270F) {
        int r0 = sub_668680(p0);
        p1 = (r0 + (p1 + 0x1));
    }
    int r1 = sub_66C050(p0, (int)p1, p2);
    if (r1 != 0) {
        sub_66A160(p0, (int)p1);
        sub_669090(p0, 1, 1);
        return 1;
    } else {
        return 0;
    }
}
