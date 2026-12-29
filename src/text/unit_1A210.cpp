/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_1A2A0` calls `sub_1A210`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_1A210`
 * Address  : 0x0001A210
 * Extent   : 0x0001A210 .. 0x0001A238 (40 bytes, 10 instructions)
 * Symbol   : `sub_1A2A0`
 * Address  : 0x0001A2A0
 * Extent   : 0x0001A2A0 .. 0x0001A350 (176 bytes, 44 instructions)
 * Callee   : `sub_123A0`, at 0x000123A0 (disc)
 * Callee   : `sub_13730`, at 0x00013730 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x00888184 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10060B90`, at 0x10060B90 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 216 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x00888184.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_1A210.cpp
 *     disc: match: 40 bytes at 0x1A210, and its TOC entries at 0x888184
 *     disc: match: 176 bytes at 0x1A2A0, and its TOC entries at 0x888184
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
 * * `sub_1A210`.  It tests a condition: when it holds, it returns `1`;
 *   otherwise it returns `0`. It returns an `int`.
 * * `sub_1A2A0`.  It calls `sub_1A210` and writes one field. It tests
 *   `r0 != 0`: when it holds, it writes one field; otherwise it writes
 *   one field. It calls `sub_123A0` and `sub_13730` and moves its
 *   variable on.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x00888184 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (one of its two functions differs).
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

struct sub_1A2A0_s0;
struct sub_1A2A0_s1;
struct sub_1A2A0_s2;
extern "C" {
int sub_1A210(char *p0);
void sub_1A2A0(struct sub_1A2A0_s2 *p0);
}

extern "C" int sub_1A210(char *p0)
{
    if (*(const unsigned int *)((char *)p0 + 0x14) == 4) {
        return 1;
    } else {
        return 0;
    }
}

struct sub_1A2A0_s0 {
    float f_0;
};
struct sub_1A2A0_s1 {
    unsigned int f_0;
};
struct sub_1A2A0_s2 {
    char pad_0[0x10];
    char *f_10;
    unsigned int f_14;
    float f_18;
};

extern "C" {
extern struct sub_1A2A0_s0 g_10060B90[];
extern struct sub_1A2A0_s1 g_10731D00[];
extern char *sub_123A0(unsigned int);
extern void sub_13730(void *, float);
}

extern "C" void sub_1A2A0(struct sub_1A2A0_s2 *p0)
{
    char *x0;
    p0->f_14 = g_10731D00->f_0;
    int r0 = sub_1A210((char *)p0);
    if (r0 != 0) {
        p0->f_18 = g_10060B90->f_0;
    } else {
        p0->f_18 = 1.0f;
    }
    x0 = p0->f_10;
    char *r1 = sub_123A0(*(const unsigned int *)(x0 + 0x14));
    sub_13730(r1, p0->f_18);
}
