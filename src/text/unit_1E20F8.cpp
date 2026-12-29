/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_1E68E0` calls `sub_1E20F8`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_1E20F8`
 * Address  : 0x001E20F8
 * Extent   : 0x001E20F8 .. 0x001E2120 (40 bytes, 10 instructions)
 * Symbol   : `sub_1E68E0`
 * Address  : 0x001E68E0
 * Extent   : 0x001E68E0 .. 0x001E6998 (184 bytes, 46 instructions)
 * Callee   : `sub_10550`, at 0x00010550 (disc)
 * Callee   : `sub_113F0`, at 0x000113F0 (disc)
 * Callee   : `sub_13450`, at 0x00013450 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 224 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_1E20F8.cpp
 *     disc: match: 40 bytes at 0x1E20F8
 *     disc: match: 184 bytes at 0x1E68E0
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
 * * `sub_1E20F8`.  It writes two fields.
 * * `sub_1E68E0`.  It calls `sub_10550` and `sub_113F0`. It tests
 *   `r1 != 0x175`: when it holds, it calls `sub_13450` and `sub_1E20F8`
 *   and `sub_10550` and a function through a pointer and returns `1`;
 *   otherwise it returns `0`. It returns an `int`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (both its functions differ).
 * * The language.  The file is C++, as the game's own files are where
 *   these functions lie: classes and their destructors are found all
 *   around them, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime; it is not measured on the code.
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

struct sub_1E20F8_s0;
extern "C" {
extern char *sub_10550(void *);
extern int sub_113F0(void *);
extern void sub_13450(void *, int);
void sub_1E20F8(char *p0);
int sub_1E68E0(char *p0, int p1);
}

struct sub_1E20F8_s0 {
    char pad_0[0x158];
    unsigned int f_158;
    unsigned int f_15c;
};

extern "C" void sub_1E20F8(char *p0)
{
    struct sub_1E20F8_s0 *q0 = (struct sub_1E20F8_s0 *)(p0 + 0x1E00);
    q0->f_158 = (q0->f_158 & -9);
    q0->f_15c = (q0->f_15c & -9);
}

extern "C" int sub_1E68E0(char *p0, int p1)
{
    char *q0 = p0 + 0x14B0;
    char *r0 = sub_10550(q0);
    int r1 = sub_113F0(r0);
    char *q1 = p0 + 0x1F68;
    if (r1 != 0x175) {
        sub_13450(q1, (int)p1);
        sub_1E20F8(p0);
        char *r4 = sub_10550(q1);
        char *v0 = *(char *const *)r4;
        char *v1 = *(char *const *)(v0 + 0xC);
        ((void (*)(void *))v1)(r4);
        return 1;
    } else {
        return 0;
    }
}
