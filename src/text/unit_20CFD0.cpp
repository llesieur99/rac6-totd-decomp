/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_20D190` calls `sub_20CFD0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_20CFD0`
 * Address  : 0x0020CFD0
 * Extent   : 0x0020CFD0 .. 0x0020D148 (376 bytes, 94 instructions)
 * Symbol   : `sub_20D190`
 * Address  : 0x0020D190
 * Extent   : 0x0020D190 .. 0x0020D1D4 (68 bytes, 17 instructions)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11520`, at 0x00011520 (disc)
 * Callee   : `sub_120F0`, at 0x000120F0 (disc)
 * Callee   : `sub_123A0`, at 0x000123A0 (disc)
 * Callee   : `sub_12C70`, at 0x00012C70 (disc)
 * Callee   : `sub_13200`, at 0x00013200 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_13860`, at 0x00013860 (disc)
 * Callee   : `sub_13930`, at 0x00013930 (disc)
 * Callee   : `sub_2031D0`, at 0x002031D0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x00896654 (disc), the first of the TOC entries the file
 *            reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 444 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x00896654.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_20CFD0.cpp
 *     disc: match: 376 bytes at 0x20CFD0, and its TOC entries at 0x896654
 *     disc: match: 68 bytes at 0x20D190, and its TOC entries at 0x896654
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
 * * `sub_20CFD0`.  It tests a condition: when it holds, it calls
 *   `sub_11520` and tests again.
 * * `sub_20D190`.  It calls `sub_20CFD0` and passes it two arguments: its
 *   first argument and the 32-bit field at 0x64 of its first argument. It
 *   then calls `sub_2031D0` and passes it its first argument.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x00896654 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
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
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (one of its two functions differs).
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

extern "C" {
extern int sub_10DC0(void *);
extern void sub_11230(void *, void *, float, float, float);
extern char *sub_11520(void *);
extern char *sub_120F0(void *);
extern char *sub_123A0(void *);
extern char *sub_12C70(void *);
extern char *sub_13200(void *);
extern char *sub_13670(void *);
extern float sub_13860(void *);
extern void sub_13930(unsigned int, void *, void *, void *);
extern void sub_2031D0(void *);
void sub_20CFD0(char *p0, char *p1);
void sub_20D190(char *p0);
}

extern "C" void sub_20CFD0(char *p0, char *p1)
{
    char *q0 = p1 + 0x1E00;
    if ((*(const unsigned int *)(p0 + 0x14) - 0x1) <= 1) {
        char *r0 = sub_11520(q0);
        if (r0 != 0
                && *(const unsigned int *)((*(char *const *)(r0
                + 0x30))) == 0) {
            char *v0 = *(char *const *)(r0 + 0x14);
            int r1 = sub_10DC0(v0);
            if (r1 != 4) {
                char *v1 = *(char *const *)(p1 + 0x14);
                char *r2 = sub_123A0(v1);
                char *r3 = sub_120F0(r2);
                char *r4 = sub_13200(r3);
                if (*(const unsigned short *)r4 == *(const unsigned int *)(p0
                        + 0x40)) {
                    float r5 = sub_13860(r2);
                    char *r6 = sub_13670(r3);
                    if (!(*(const float *)(r6 + 0x10) <= r5)) {
                        char *r7 = sub_12C70(v1);
                        char *v2 = *(char *const *)(v0 + 0x54);
                        char *v3 = *(char *const *)(v2 + 0x40);
                        char *q1 = v3 + 0x80;
                        sub_11230(v0, q1, 0.0f, 1.0f, 0.05f);
                        char *r9 = sub_12C70(v0);
                        sub_13930(*(const unsigned int *)(v1 + 0x94),
                                  r7,
                                  r9,
                                  v0);
                    }
                }
            }
        }
    }
}

extern "C" void sub_20D190(char *p0)
{
    sub_20CFD0(p0, (char *)(*(const unsigned int *)(p0 + 0x64)));
    sub_2031D0(p0);
}
