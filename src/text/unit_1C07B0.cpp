/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_1C0828` calls `sub_1C07B0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_1C07B0`
 * Address  : 0x001C07B0
 * Extent   : 0x001C07B0 .. 0x001C0828 (120 bytes, 30 instructions)
 * Symbol   : `sub_1C0828`
 * Address  : 0x001C0828
 * Extent   : 0x001C0828 .. 0x001C0948 (288 bytes, 72 instructions)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_10550`, at 0x00010550 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_113F0`, at 0x000113F0 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_C1158`, at 0x000C1158 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 408 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_1C07B0.cpp
 *     disc: match: 120 bytes at 0x1C07B0
 *     disc: match: 288 bytes at 0x1C0828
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
 * * `sub_1C07B0`.  It calls `sub_137E0` and passes it two arguments: the
 *   address of a local of its frame and 74. It writes the 32-bit field at
 *   0x14 of its first argument into a local of its frame; it writes 1
 *   into a local of its frame; it writes 1 into a local of its frame. It
 *   then calls `sub_11070` and passes it two arguments: the address of a
 *   local of its frame and the address of a local of its frame. It copies
 *   a local of its frame to the 32-bit field at 0x810 of the object its
 *   first argument points to.
 * * `sub_1C0828`.  It calls `sub_C1158`. It tests `p0->f_845 == 1`: when
 *   it holds, it calls `sub_10550` and `sub_113F0` and tests again. It
 *   calls `sub_1C07B0`.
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

struct sub_1C0828_s0;
struct sub_1C0828_s1;
struct sub_1C0828_s2;
struct sub_1C0828_s3;
extern "C" {
void sub_1C07B0(void *p0);
void sub_1C0828(struct sub_1C0828_s3 *p0);
}

struct sub_1C07B0_l0 {
    unsigned int f_0;
    char pad_4[12];
};
struct sub_1C07B0_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
    char pad_7f[1];
};

extern "C" {
extern void sub_11070(struct sub_1C07B0_l0 *, void *);
extern void sub_137E0(void *, int);
}

extern "C" void sub_1C07B0(void *p0)
{
    struct sub_1C07B0_l0 l0;
    struct sub_1C07B0_l1 l1;
    sub_137E0(&l1, 0x4A);
    l1.f_7e = 1;
    l1.f_0 = *(const unsigned int *)((char *)p0 + 0x14);
    l1.f_64 = 1;
    sub_11070(&l0, &l1);
    *(unsigned int *)((char *)p0 + 0x810) = l0.f_0;
}

struct sub_1C0828_s0 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_1C0828_s1 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_1C0828_s2 {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[0x2E];
    struct sub_1C0828_s0 *f_80;
    char pad_84[0x4];
    struct sub_1C0828_s1 *f_88;
};
struct sub_1C0828_s3 {
    char pad_0[0x14];
    struct sub_1C0828_s2 *f_14;
    char pad_18[0x82D];
    unsigned char f_845;
};

extern "C" {
extern void sub_10350(void *, void *);
extern char *sub_10550(void *);
extern int sub_113F0(void *);
extern void sub_116A0(unsigned int, int);
extern void sub_C1158(void *);
}

extern "C" void sub_1C0828(struct sub_1C0828_s3 *p0)
{
    sub_C1158(p0);
    char *q0 = (char *)p0 + 0x54;
    if (p0->f_845 == 1) {
        char *r2 = sub_10550(q0);
        int r3 = sub_113F0(r2);
        if (r3 == 0x381) {
            sub_116A0((unsigned int)p0->f_14, 0);
            struct sub_1C0828_s2 *v0 = p0->f_14;
            if (v0->f_50 != 0xFFFF) {
                struct sub_1C0828_s0 *v2 = v0->f_80;
                struct sub_1C0828_s1 *v1 = v0->f_88;
                sub_10350(v2, v1);
                if (v2 != 0) {
                    v2->f_79 = (v2->f_79 & 0xFFFFFFF7);
                }
                if (v1 != 0) {
                    v1->f_79 = (v1->f_79 & 0xFFFFFFF7);
                }
            }
            return;
        }
    }
    sub_1C07B0(p0);
}
