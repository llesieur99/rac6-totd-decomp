/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_3C5430` calls `sub_3C5020`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_3C5020`
 * Address  : 0x003C5020
 * Extent   : 0x003C5020 .. 0x003C505C (60 bytes, 15 instructions)
 * Symbol   : `sub_3C5430`
 * Address  : 0x003C5430
 * Extent   : 0x003C5430 .. 0x003C54EC (188 bytes, 47 instructions)
 * Callee   : `sub_24EF38`, at 0x0024EF38 (disc)
 * Callee   : `sub_24FFF8`, at 0x0024FFF8 (disc)
 * Callee   : `sub_252508`, at 0x00252508 (disc)
 * Callee   : `sub_252698`, at 0x00252698 (disc)
 * Callee   : `sub_253048`, at 0x00253048 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A3954 (disc), the first of the TOC entries the file
 *            reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 248 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008A3954.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_3C5020.cpp
 *     disc: match: 60 bytes at 0x3C5020, and its TOC entries at 0x8A3954
 *     disc: match: 188 bytes at 0x3C5430, and its TOC entries at 0x8A3954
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
 * * `sub_3C5020`.  It writes 0 into the byte at 0x87 of the object its
 *   first argument points to. It calls `sub_253048` and passes it two
 *   arguments: the address 0xB4 bytes into its first argument and 0.
 * * `sub_3C5430`.  It tests `p0->f_89 == 0`: when it holds, it writes two
 *   fields. It calls `sub_3C5020` and `sub_253048`. It tests `p1 != 0`:
 *   when it holds, it calls `sub_24EF38` and `sub_24FFF8` and
 *   `sub_252698` and `sub_252508`.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A3954 on.  The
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

struct sub_3C5430_s0;
extern "C" {
extern void sub_253048(void *, int);
void sub_3C5020(char *p0);
void sub_3C5430(struct sub_3C5430_s0 *p0, int p1);
}

extern "C" void sub_3C5020(char *p0)
{
    char *q0 = (char *)p0 + 0xB4;
    *(unsigned char *)((char *)p0 + 0x87) = 0;
    sub_253048(q0, 0);
}

struct sub_3C5430_s0 {
    char pad_0[0x80];
    float f_80;
    char pad_84[0x5];
    unsigned char f_89;
    char pad_8a[0x26];
    float f_b0;
};

extern "C" {
extern char *sub_24EF38(void *);
extern void sub_24FFF8(void *, float);
extern void sub_252508(void *);
extern char *sub_252698(void *);
}

extern "C" void sub_3C5430(struct sub_3C5430_s0 *p0, int p1)
{
    if (p0->f_89 == 0) {
        p0->f_80 = 3.0f;
        p0->f_89 = 1;
    }
    sub_3C5020((char *)p0);
    char *q0 = (char *)p0 + 0xB4;
    sub_253048(q0, 0);
    if (p1 != 0) {
        char *r2 = sub_24EF38((void *)p1);
        sub_24FFF8(r2, p0->f_b0);
        char *r4 = sub_252698((void *)p1);
        sub_252508(((r4 + 0x10000) - 0x77D8));
    }
}
