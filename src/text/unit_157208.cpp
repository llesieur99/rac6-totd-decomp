/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_157658` calls `sub_157208`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_157208`
 * Address  : 0x00157208
 * Extent   : 0x00157208 .. 0x00157264 (92 bytes, 23 instructions)
 * Symbol   : `sub_157658`
 * Address  : 0x00157658
 * Extent   : 0x00157658 .. 0x0015772C (212 bytes, 53 instructions)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_C11E0`, at 0x000C11E0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00892898, 0x008928A4, 0x008928A8 (disc),
 *            the slots of the three TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 304 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_157208.cpp
 *     disc: match: 92 bytes at 0x157208, and its TOC entries at 0x892898,
 *       0x8928A4, 0x8928A8
 *     disc: match: 212 bytes at 0x157658, and its TOC entries at 0x892898,
 *       0x8928A4, 0x8928A8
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
 * * `sub_157208`.  It calls `sub_12960`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_C11E0`.
 * * `sub_157658`.  It writes one field. It tests `v0 != 0`: when it
 *   holds, it calls `sub_11230` and `sub_137E0` and `sub_11070` and
 *   writes one field. It calls `sub_157208`.
 *
 * The TOC
 * -------
 * The functions read three entries of the TOC; they do not follow each
 * other.  The compiler writes a file's entries in the order of their
 * first use, function after function, so other functions of the game's
 * file read the entries between them first.  The gate compiles the file
 * to the compiler's assembly, gives each entry a section of its own and
 * places it at the slot whose entry holds the same value on the disc, and
 * compares the linked entries with the disc's; each one holds the address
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
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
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

struct sub_157208_s0;
struct sub_157208_s1;
struct sub_157658_s0;
struct sub_157658_s1;
struct sub_157658_s2;
struct sub_157658_s3;
struct sub_157658_s4;
extern "C" {
void sub_157208(struct sub_157208_s1 *p0);
void sub_157658(struct sub_157658_s4 *p0);
}

struct sub_157208_s0 {
    char pad_0[0x20];
    unsigned long long f_20;
};
struct sub_157208_s1 {
    char pad_0[0x10];
    char *f_10;
};

extern "C" {
extern char *sub_12960(void *, int);
extern void sub_C11E0(void *, unsigned long long);
}

extern "C" void sub_157208(struct sub_157208_s1 *p0)
{
    char *q0 = p0->f_10 + 0x8;
    struct sub_157208_s0 *r0 = (struct sub_157208_s0 *)(sub_12960(q0, 0x69));
    if (r0 != 0) {
        sub_C11E0(p0->f_10, r0->f_20);
    }
}

struct sub_157658_l0 {
    unsigned int f_0;
    char pad_4[12];
};
struct sub_157658_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
    char pad_7f[1];
};

struct sub_157658_s0 {
    char pad_0[0x8];
    unsigned char f_8;
};
struct sub_157658_s1 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_157658_s2 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_157658_s3 {
    char pad_0[0x54];
    struct sub_157658_s1 *f_54;
};
struct sub_157658_s4 {
    char pad_0[0x4];
    struct sub_157658_s3 *f_4;
    char pad_8[0x8];
    struct sub_157658_s2 *f_10;
    char pad_14[0xC];
    unsigned int f_20;
};

extern "C" {
extern void sub_11070(struct sub_157658_l0 *, void *);
extern void sub_11230(void *, void *, float, float, float);
extern void sub_137E0(void *, int);
}

extern "C" void sub_157658(struct sub_157658_s4 *p0)
{
    struct sub_157658_l0 l0;
    struct sub_157658_l1 l1;
    struct sub_157658_s0 *q0 = (struct sub_157658_s0 *)((char *)p0 + 0x14);
    unsigned char v0 = q0->f_8;
    q0->f_8 = 0;
    if (v0 != 0) {
        struct sub_157658_s3 *v1 = p0->f_4;
        struct sub_157658_s1 *v2 = v1->f_54;
        char *v3 = v2->f_40;
        char *q1 = v3 + 0x60;
        sub_11230(v1, q1, 0.0f, 1.0f, 0.05f);
        struct sub_157658_s2 *v4 = p0->f_10;
        sub_137E0(&l1, 0x4B);
        l1.f_7e = 1;
        unsigned int v5 = v4->f_14;
        l1.f_0 = v5;
        l1.f_64 = 1;
        sub_11070(&l0, &l1);
        unsigned int v6 = l0.f_0;
        p0->f_20 = v6;
    }
    sub_157208((struct sub_157208_s1 *)p0);
}
