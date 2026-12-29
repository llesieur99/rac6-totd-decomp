/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_144C70` calls `sub_144C68`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_144C68`
 * Address  : 0x00144C68
 * Extent   : 0x00144C68 .. 0x00144C70 (8 bytes, 2 instructions)
 * Symbol   : `sub_144C70`
 * Address  : 0x00144C70
 * Extent   : 0x00144C70 .. 0x00144CAC (60 bytes, 15 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 68 bytes of the
 *            two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_144C68.cpp
 *     disc: match: 8 bytes at 0x144C68
 *     disc: match: 60 bytes at 0x144C70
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
 * * `sub_144C68`.  It returns the 32-bit value at offset 0x10 of the
 *   object, zero-extended.
 * * `sub_144C70`.  It calls `sub_144C68` and writes two fields.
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
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A routine of the file a caller hands more arguments than
 *   it reads - `sub_144C68` - takes them all: a parameter the code does
 *   not read changes none of its bytes, and C++ does not let a call hand
 *   more arguments than the definition takes.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_144C70_s0;
struct sub_144C70_s1;
struct sub_144C70_s2;
extern "C" {
unsigned int sub_144C68(const char *object, int p0);
void sub_144C70(struct sub_144C70_s2 *p0, int p1);
}

extern "C" unsigned int sub_144C68(const char *object, int p0)
{
    return *(const unsigned int *)(object + 0x10);
}

struct sub_144C70_s0 {
    char pad_0[0x6EC];
    unsigned char f_6ec;
};
struct sub_144C70_s1 {
    char pad_0[0x5B4];
    unsigned int f_5b4;
};
struct sub_144C70_s2 {
    char pad_0[0x10];
    struct sub_144C70_s1 *f_10;
    char pad_14[0x14];
    unsigned int f_28;
};


extern "C" void sub_144C70(struct sub_144C70_s2 *p0, int p1)
{
    struct sub_144C70_s1 *v0 = p0->f_10;
    v0->f_5b4 = p0->f_28;
    struct sub_144C70_s0 *r0 =
        (struct sub_144C70_s0 *)(sub_144C68((char *)p0, p1));
    r0->f_6ec = 0;
}
