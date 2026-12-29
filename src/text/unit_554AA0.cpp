/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_5550C0` calls `sub_554AA0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_554AA0`
 * Address  : 0x00554AA0
 * Extent   : 0x00554AA0 .. 0x00554BA0 (256 bytes, 64 instructions)
 * Symbol   : `sub_5550C0`
 * Address  : 0x005550C0
 * Extent   : 0x005550C0 .. 0x00555150 (144 bytes, 36 instructions)
 * Callee   : `sub_24F1D8`, at 0x0024F1D8 (disc)
 * Callee   : `sub_251738`, at 0x00251738 (disc)
 * Callee   : `sub_251B98`, at 0x00251B98 (disc)
 * Callee   : `sub_251EF8`, at 0x00251EF8 (disc)
 * Callee   : `sub_252348`, at 0x00252348 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 400 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_554AA0.cpp
 *     disc: match: 256 bytes at 0x554AA0
 *     disc: match: 144 bytes at 0x5550C0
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
 * * `sub_554AA0`.  It calls `sub_252348` and `sub_251738` and
 *   `sub_251EF8`. It tests `r2 != 0`: when it holds, it writes two fields
 *   and returns `0`; otherwise it calls `sub_24F1D8` and `sub_251EF8`,
 *   writes one field and returns `1`. It returns an `int`.
 * * `sub_5550C0`.  It calls `sub_554AA0` and `sub_251B98`. It tests
 *   `p0->f_188 != 0 && p0->f_44 != 0`: when it holds, it writes five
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
 *   and uses.  A parameter `sub_554AA0` and `sub_5550C0` hands unchanged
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

struct sub_554AA0_s0;
struct sub_5550C0_s0;
extern "C" {
int sub_554AA0(struct sub_554AA0_s0 *p0, char *p1);
void sub_5550C0(struct sub_5550C0_s0 *p0, char *p1);
}

struct sub_554AA0_s0 {
    char pad_0[0x188];
    unsigned int f_188;
    unsigned int f_18c;
};

extern "C" {
extern char *sub_24F1D8(void *, int, void *, unsigned long long *, int);
extern char *sub_251738(void *, int, void *, int, void *);
extern int sub_251EF8(void *, int);
extern char *sub_252348(void);
}

extern "C" int sub_554AA0(struct sub_554AA0_s0 *p0, char *p1)
{
    unsigned long long l0;
    char *r0 = sub_252348();
    char *q0 = (char *)p0 + 0x188;
    char *r1 = sub_251738(r0, 0, p1, 1, q0);
    int r2 = sub_251EF8(r1, 0);
    if (r2 != 0) {
        p0->f_188 = 0;
        p0->f_18c = 0;
        return 0;
    } else {
        l0 = 0;
        char *r3 = sub_24F1D8(r0, 0, p1, &l0, 3);
        sub_251EF8(r3, 0);
        p0->f_18c = l0;
        return 1;
    }
}

struct sub_5550C0_s0 {
    char pad_0[0x2C];
    unsigned int f_2c;
    unsigned int f_30;
    unsigned int f_34;
    unsigned int f_38;
    char pad_3c[0x8];
    unsigned int f_44;
    char pad_48[0x140];
    unsigned int f_188;
    char pad_18c[0x4];
    unsigned int f_190;
};

extern "C" {
extern void sub_251B98(void *, void *, int);
}

extern "C" void sub_5550C0(struct sub_5550C0_s0 *p0, char *p1)
{
    sub_554AA0((struct sub_554AA0_s0 *)p0, p1);
    char *q0 = (char *)p0 + 0x88;
    sub_251B98(q0, p1, 0xFF);
    if (p0->f_188 != 0 && p0->f_44 != 0) {
        p0->f_30 = 1;
        p0->f_2c = 0;
        p0->f_34 = 0;
        p0->f_38 = 2;
        p0->f_190 = 0x78;
    }
}
