/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_5EF50` calls `sub_5EE38`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_5EE38`
 * Address  : 0x0005EE38
 * Extent   : 0x0005EE38 .. 0x0005EE60 (40 bytes, 10 instructions)
 * Symbol   : `sub_5EF50`
 * Address  : 0x0005EF50
 * Extent   : 0x0005EF50 .. 0x0005F00C (188 bytes, 47 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_3AEF0`, at 0x0003AEF0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 228 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_5EE38.cpp
 *     disc: match: 40 bytes at 0x5EE38
 *     disc: match: 188 bytes at 0x5EF50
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
 * * `sub_5EE38`.  It reads the pointer at 0x10 of the object its first
 *   argument points to, takes the entry 0x38 bytes into what it points
 *   to, and returns the pointer at 0x0 of that entry when the 32-bit
 *   field at 0x8 of the entry is 1345; otherwise it returns 0.
 * * `sub_5EF50`.  It calls `sub_5EE38` and writes two fields. It tests
 *   `r0->f_14 != 0`: when it holds, it calls `sub_3AEF0`. It calls
 *   `sub_11230`.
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

struct sub_5EF50_s0;
struct sub_5EF50_s1;
struct sub_5EF50_s2;
struct sub_5EF50_s3;
struct sub_5EF50_s4;
extern "C" {
void *sub_5EE38(const char *object);
void sub_5EF50(struct sub_5EF50_s4 *p0);
}

extern "C" void *sub_5EE38(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0x38;

    if (*(const int *)(entry + 0x8) == 1345)
        return *(void *const *)entry;
    return 0;
}

struct sub_5EF50_s0 {
    unsigned int f_0;
    float f_4;
    float f_8;
    float f_c;
    unsigned int f_10;
    unsigned int f_14;
};
struct sub_5EF50_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_5EF50_s2 {
    char pad_0[0x54];
    struct sub_5EF50_s1 *f_54;
};
struct sub_5EF50_s3 {
    char pad_0[0x14];
    struct sub_5EF50_s2 *f_14;
};
struct sub_5EF50_s4 {
    char pad_0[0x10];
    struct sub_5EF50_s3 *f_10;
    unsigned int f_14;
    char pad_18[0x4];
    unsigned int f_1c;
};

extern "C" {
extern void sub_11230(void *, void *, float, float, float);
extern void sub_3AEF0(unsigned int, void *, int);
}

extern "C" void sub_5EF50(struct sub_5EF50_s4 *p0)
{
    struct sub_5EF50_s0 *r0 = (struct sub_5EF50_s0 *)(sub_5EE38((char *)p0));
    p0->f_14 = r0->f_0;
    float v0 = r0->f_4;
    float v1 = r0->f_8;
    float v2 = r0->f_c;
    p0->f_1c = r0->f_10;
    if (r0->f_14 != 0) {
        sub_3AEF0((unsigned int)p0->f_10, (void *)r0->f_14, 0);
    }
    struct sub_5EF50_s3 *v3 = p0->f_10;
    struct sub_5EF50_s2 *v4 = v3->f_14;
    struct sub_5EF50_s1 *v5 = v4->f_54;
    sub_11230(v4, (void *)((p0->f_14 << 5) + v5->f_40), v0, v1, v2);
}
