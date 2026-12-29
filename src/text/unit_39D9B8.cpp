/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_39DA50` calls `sub_39D9B8`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_39D9B8`
 * Address  : 0x0039D9B8
 * Extent   : 0x0039D9B8 .. 0x0039DA4C (148 bytes, 37 instructions)
 * Symbol   : `sub_39DA50`
 * Address  : 0x0039DA50
 * Extent   : 0x0039DA50 .. 0x0039DA68 (24 bytes, 6 instructions)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 172 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_39D9B8.cpp
 *     disc: match: 148 bytes at 0x39D9B8
 *     disc: match: 24 bytes at 0x39DA50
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
 * * `sub_39D9B8`.  It calls `sub_252E28` and `sub_24F0E8` and writes five
 *   fields.
 * * `sub_39DA50`.  It tests `p0->f_2c != 0`: when it holds, it calls
 *   `sub_39D9B8`.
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

struct sub_39D9B8_s0;
struct sub_39DA50_s0;
extern "C" {
void sub_39D9B8(struct sub_39D9B8_s0 *p0);
void sub_39DA50(struct sub_39DA50_s0 *p0);
}

struct sub_39D9B8_l0 {
    unsigned short f_0;
    unsigned short f_2;
    char pad_4[12];
};
struct sub_39D9B8_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
    char pad_7f[1];
};

struct sub_39D9B8_s0 {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x4];
    unsigned char f_1c;
    char pad_1d[0x1];
    unsigned short f_1e;
    unsigned short f_20;
    char pad_22[0x2];
    unsigned int f_24;
    char pad_28[0x4];
    unsigned char f_2c;
};

extern "C" {
extern void sub_24F0E8(struct sub_39D9B8_l0 *, void *);
extern void sub_252E28(void *, int);
}

extern "C" void sub_39D9B8(struct sub_39D9B8_s0 *p0)
{
    struct sub_39D9B8_l0 l0;
    struct sub_39D9B8_l1 l1;
    sub_252E28(&l1, 1);
    l1.f_7e = 1;
    l1.f_64 = 1;
    l1.f_0 = p0->f_14;
    sub_24F0E8(&l0, &l1);
    p0->f_1e = l0.f_0;
    p0->f_20 = l0.f_2;
    p0->f_2c = 1;
    p0->f_1c = 1;
    p0->f_24 = 1;
}

struct sub_39DA50_s0 {
    char pad_0[0x2C];
    unsigned char f_2c;
};


extern "C" void sub_39DA50(struct sub_39DA50_s0 *p0)
{
    if (p0->f_2c != 0) {
        sub_39D9B8((struct sub_39D9B8_s0 *)p0);
    }
}
