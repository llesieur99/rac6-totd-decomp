/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_123810` calls `sub_123400`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_123400`
 * Address  : 0x00123400
 * Extent   : 0x00123400 .. 0x00123480 (128 bytes, 32 instructions)
 * Symbol   : `sub_123810`
 * Address  : 0x00123810
 * Extent   : 0x00123810 .. 0x0012384C (60 bytes, 15 instructions)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_CF9B0`, at 0x000CF9B0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 188 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_123400.cpp
 *     disc: match: 128 bytes at 0x123400
 *     disc: match: 60 bytes at 0x123810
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
 * * `sub_123400`.  It tests `v0 != 0`: when it holds, it calls
 *   `sub_103E0` and writes one field. It writes three fields.
 * * `sub_123810`.  It calls `sub_CF9B0` and passes it the address 0x20
 *   bytes into its first argument. It then calls `sub_123400` and passes
 *   it its first argument.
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

struct sub_123400_s0;
struct sub_123400_s1;
struct sub_123400_s2;
struct sub_123400_s3;
extern "C" {
extern void sub_CF9B0(void *);
void sub_123400(struct sub_123400_s3 *p0);
void sub_123810(char *p0);
}

struct sub_123400_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_123400_s1 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_123400_s2 {
    char pad_0[0x550];
    char *f_550;
};
struct sub_123400_s3 {
    char pad_0[0x10];
    struct sub_123400_s2 *f_10;
    char pad_14[0xA8];
    unsigned char f_bc;
};

extern "C" {
extern void sub_103E0(void *, int);
}

extern "C" void sub_123400(struct sub_123400_s3 *p0)
{
    char *q0 = (char *)p0 + 0xB8;
    unsigned char v0 = p0->f_bc;
    if (v0 != 0) {
        sub_103E0(q0, 0);
        p0->f_bc = 0;
    }
    struct sub_123400_s2 *v1 = p0->f_10;
    struct sub_123400_s1 *q1 = (struct sub_123400_s1 *)((char *)p0 + 0xCC);
    char *v2 = v1->f_550;
    float v3 = q1->f_0;
    float v4 = q1->f_4;
    struct sub_123400_s0 *q2 = (struct sub_123400_s0 *)(v2 + 0x1C4);
    float v5 = q1->f_8;
    q2->f_0 = v3;
    q2->f_4 = v4;
    q2->f_8 = v5;
}

extern "C" void sub_123810(char *p0)
{
    char *q0 = p0 + 0x20;
    sub_CF9B0(q0);
    sub_123400((struct sub_123400_s3 *)p0);
}
