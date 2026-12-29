/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_72298` calls `sub_721B0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_721B0`
 * Address  : 0x000721B0
 * Extent   : 0x000721B0 .. 0x0007220C (92 bytes, 23 instructions)
 * Symbol   : `sub_72298`
 * Address  : 0x00072298
 * Extent   : 0x00072298 .. 0x00072300 (104 bytes, 26 instructions)
 * Callee   : `sub_10620`, at 0x00010620 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 196 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_721B0.cpp
 *     disc: match: 92 bytes at 0x721B0
 *     disc: match: 104 bytes at 0x72298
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
 * * `sub_721B0`.  It calls a function through a pointer and writes one
 *   field.
 * * `sub_72298`.  It calls `sub_10620` and `sub_721B0` and writes two
 *   fields.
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

struct sub_721B0_s0;
struct sub_721B0_s1;
struct sub_721B0_s2;
struct sub_72298_s0;
struct sub_72298_s1;
extern "C" {
void sub_721B0(struct sub_721B0_s1 *p0, struct sub_721B0_s2 *p1);
void sub_72298(struct sub_72298_s1 *p0, unsigned int p1);
}

struct sub_721B0_ivec4 {
    unsigned int x;
    unsigned int y;
    unsigned int z;
    unsigned int w;
} __attribute__((aligned(16)));

struct sub_721B0_s0 {
    char pad_0[0x4C];
    char *f_4c;
};
struct sub_721B0_s1 {
    struct sub_721B0_s0 *f_0;
    char pad_4[0x7C];
    struct sub_721B0_ivec4 f_80;
    unsigned int f_90;
};
struct sub_721B0_s2 {
    struct sub_721B0_ivec4 f_0;
};

extern "C" void sub_721B0(struct sub_721B0_s1 *p0, struct sub_721B0_s2 *p1)
{
    p0->f_80 = p1->f_0;
    ((void (*)(void *, unsigned int))(p0->f_0)->f_4c)(p0, p0->f_90);
}

struct sub_72298_s0 {
    char pad_0[0x8];
    char *f_8;
};
struct sub_72298_s1 {
    char pad_0[0x90];
    unsigned int f_90;
    unsigned int f_94;
};

extern "C" {
extern char *sub_10620(void *);
}

extern "C" void sub_72298(struct sub_72298_s1 *p0, unsigned int p1)
{
    struct sub_72298_s0 *r0 = (struct sub_72298_s0 *)(sub_10620(p0));
    p0->f_90 = p1;
    p0->f_94 = 0;
    char *v0 = r0->f_8;
    char *q0 = v0 + 0x20;
    sub_721B0((struct sub_721B0_s1 *)p0, (struct sub_721B0_s2 *)q0);
}
