/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_FFA10` calls `sub_FFA08`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_FFA08`
 * Address  : 0x000FFA08
 * Extent   : 0x000FFA08 .. 0x000FFA10 (8 bytes, 2 instructions)
 * Symbol   : `sub_FFA10`
 * Address  : 0x000FFA10
 * Extent   : 0x000FFA10 .. 0x000FFAFC (236 bytes, 59 instructions)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_12580`, at 0x00012580 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_C04D0`, at 0x000C04D0 (disc)
 * Callee   : `sub_180128`, at 0x00180128 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 244 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_FFA08.cpp
 *     disc: match: 8 bytes at 0xFFA08
 *     disc: match: 236 bytes at 0xFFA10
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
 * * `sub_FFA08`.  It returns the 32-bit value at offset 0x10 of the
 *   object, zero-extended.
 * * `sub_FFA10`.  It calls `sub_12580` and passes it two arguments: the
 *   32-bit field at 0x4 of its first argument and -1. It then calls
 *   `sub_FFA08` and passes it its first argument. It then calls
 *   `sub_180128` and passes it the result of the second call. It then
 *   calls `sub_137E0` and passes it two arguments: the address of a local
 *   of its frame and 49. It writes the 32-bit field at 0x14 of the object
 *   pointed to by the pointer at 0x10 of its first argument into a local
 *   of its frame; it writes 1 into a local of its frame. It then calls
 *   `sub_11070` and passes it two arguments: the address of a local of
 *   its frame and the address of a local of its frame. It then calls
 *   `sub_C04D0` and passes it three arguments: the 32-bit field at 0x10
 *   of its first argument; 1; and 6. It sets the bits 0x2 of the 32-bit
 *   field at 0x68 of the object pointed to by the pointer at 0x4 of its
 *   first argument; it writes a value computed from the 64-bit field at
 *   0x118 of the object pointed to by the pointer at 0x4 of its first
 *   argument into the 64-bit field at 0x118 of the object pointed to by
 *   the pointer at 0x4 of its first argument; it writes a value computed
 *   from the 64-bit field at 0x118 of the object pointed to by the
 *   pointer at 0x4 of its first argument and the byte at 0x0 of the
 *   object pointed to by the pointer at 0x6C of the object pointed to by
 *   the pointer at 0x54 of the object pointed to by the pointer at 0x4 of
 *   its first argument into the 64-bit field at 0x118 of the object
 *   pointed to by the pointer at 0x4 of its first argument.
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
 * * The order of the stores.  `sub_FFA10` writes stores in another order
 *   than the code: the compiler's scheduler moves stores, and the source
 *   writes them in an order that gives the retail one, which need not be
 *   the authors' order.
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

struct sub_FFA10_s0;
struct sub_FFA10_s1;
struct sub_FFA10_s2;
struct sub_FFA10_s3;
struct sub_FFA10_s4;
struct sub_FFA10_s5;
struct sub_FFA10_s6;
extern "C" {
unsigned int sub_FFA08(const char *object);
void sub_FFA10(struct sub_FFA10_s6 *p0);
}

extern "C" unsigned int sub_FFA08(const char *object)
{
    return *(const unsigned int *)(object + 0x10);
}

struct sub_FFA10_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
};

struct sub_FFA10_s0 {
    unsigned char f_0;
};
struct sub_FFA10_s1 {
    char pad_0[0x6C];
    struct sub_FFA10_s0 *f_6c;
};
struct sub_FFA10_s2 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_FFA10_s3 {
    char pad_0[0x118];
    unsigned long long f_118;
};
struct sub_FFA10_s4 {
    char pad_0[0x54];
    struct sub_FFA10_s1 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_FFA10_s5 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_FFA10_s6 {
    char pad_0[0x4];
    struct sub_FFA10_s5 *f_4;
    char pad_8[0x8];
    struct sub_FFA10_s2 *f_10;
};

extern "C" {
extern void sub_11070(void *, void *);
extern void sub_12580(unsigned int, int);
extern void sub_137E0(void *, int);
extern void sub_C04D0(unsigned int, int, int);
extern void sub_180128(unsigned int);
}

extern "C" void sub_FFA10(struct sub_FFA10_s6 *p0)
{
    char l0[16];
    struct sub_FFA10_l1 l1;
    sub_12580((unsigned int)p0->f_4, -1);
    unsigned int r1 = sub_FFA08((char *)p0);
    sub_180128(r1);
    struct sub_FFA10_s2 *v0 = p0->f_10;
    sub_137E0(&l1, 0x31);
    l1.f_0 = v0->f_14;
    l1.f_64 = 1;
    sub_11070(l0, &l1);
    sub_C04D0((unsigned int)p0->f_10, 1, 6);
    struct sub_FFA10_s3 *v1 = (struct sub_FFA10_s3 *)p0->f_4;
    v1->f_118 = ((unsigned long long)v1->f_118 & 0xFFFFFFFFFFFFFFFEULL);
    struct sub_FFA10_s4 *v2 = (struct sub_FFA10_s4 *)p0->f_4;
    struct sub_FFA10_s1 *v3 = v2->f_54;
    struct sub_FFA10_s0 *v4 = v3->f_6c;
    v2->f_118 = (v2->f_118 | ((unsigned long long)1 << v4->f_0));
    struct sub_FFA10_s5 *v5 = p0->f_4;
    v5->f_68 = (v5->f_68 | 2);
}
