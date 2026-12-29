/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_213A20` calls `sub_212C18`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_212C18`
 * Address  : 0x00212C18
 * Extent   : 0x00212C18 .. 0x00212D34 (284 bytes, 71 instructions)
 * Symbol   : `sub_213A20`
 * Address  : 0x00213A20
 * Extent   : 0x00213A20 .. 0x00213AD4 (180 bytes, 45 instructions)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_12030`, at 0x00012030 (disc)
 * Callee   : `sub_12130`, at 0x00012130 (disc)
 * Callee   : `sub_13480`, at 0x00013480 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00896888, 0x0089688C, 0x00896910, 0x0089695C (disc),
 *            the slots of the four TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 464 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_212C18.cpp
 *     disc: match: 284 bytes at 0x212C18, and its TOC entries at 0x896888,
 *       0x89688C, 0x896910, 0x89695C
 *     disc: match: 180 bytes at 0x213A20, and its TOC entries at 0x896888,
 *       0x89688C, 0x896910, 0x89695C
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
 * * `sub_212C18`.  It tests `v0 != 0`: when it holds, it calls
 *   `sub_13480` and `sub_12130` and `sub_103E0` and `sub_137E0` and
 *   `sub_11070` and a function through a pointer, writes one field and
 *   tests again.
 * * `sub_213A20`.  It calls `sub_11230` and `sub_212C18` and writes one
 *   field.
 *
 * The TOC
 * -------
 * The functions read four entries of the TOC; they do not follow each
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
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (both its functions differ).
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

struct sub_212C18_s0;
struct sub_212C18_s1;
struct sub_212C18_s2;
struct sub_212C18_s3;
struct sub_212C18_s4;
struct sub_212C18_s5;
struct sub_212C18_s6;
struct sub_212C18_s7;
struct sub_212C18_s8;
struct sub_213A20_s0;
struct sub_213A20_s1;
struct sub_213A20_s2;
struct sub_213A20_s3;
struct sub_213A20_s4;
struct sub_213A20_s5;
extern "C" {
void sub_212C18(struct sub_212C18_s8 *p0);
void sub_213A20(struct sub_213A20_s5 *p0);
}

struct sub_212C18_l2 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
};

struct sub_212C18_s0 {
    char pad_0[0x5C];
    float f_5c;
};
struct sub_212C18_s1 {
    char pad_0[0x18];
    char *f_18;
};
struct sub_212C18_s2 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_212C18_s3 {
    struct sub_212C18_s1 *f_0;
};
struct sub_212C18_s4 {
    char pad_0[0x48];
    unsigned long long f_48;
};
struct sub_212C18_s5 {
    char pad_0[0x40];
    struct sub_212C18_s2 *f_40;
};
struct sub_212C18_s6 {
    char pad_0[0x40];
    struct sub_212C18_s3 *f_40;
};
struct sub_212C18_s7 {
    char pad_0[0x90];
    unsigned int f_90;
};
struct sub_212C18_s8 {
    char pad_0[0x4];
    struct sub_212C18_s7 *f_4;
    char pad_8[0xF8];
    struct sub_212C18_s6 *f_100;
};

extern "C" {
extern void sub_103E0(void *, int);
extern void sub_11070(void *, void *);
extern char *sub_12030(void *);
extern void sub_12130(void *, unsigned long long *);
extern char *sub_13480(void *);
extern void sub_137E0(void *, int);
}

extern "C" void sub_212C18(struct sub_212C18_s8 *p0)
{
    char l0[8];
    unsigned long long l1;
    struct sub_212C18_l2 l2;
    unsigned int v0 = (unsigned int)p0->f_100;
    if (v0 != 0) {
        char *r0 = sub_13480((void *)v0);
        if (r0 != 0) {
            struct sub_212C18_s0 *r1 = (struct sub_212C18_s0 *)(sub_12030(r0));
            r1->f_5c = 0.008333334f;
        }
        struct sub_212C18_s7 *v1 = p0->f_4;
        struct sub_212C18_s4 *v2 = (struct sub_212C18_s4 *)p0->f_100;
        unsigned int v3 = v1->f_90;
        unsigned long long v4 = v2->f_48;
        l1 = v4;
        sub_12130((void *)v3, &l1);
        char *q0 = (char *)p0 + 0x168;
        sub_103E0(q0, 0);
        struct sub_212C18_s5 *v5 = (struct sub_212C18_s5 *)p0->f_100;
        struct sub_212C18_s2 *v6 = v5->f_40;
        sub_137E0(&l2, 0x27);
        unsigned int v7 = v6->f_14;
        l2.f_64 = 1;
        l2.f_0 = v7;
        sub_11070(l0, &l2);
        struct sub_212C18_s6 *v8 = p0->f_100;
        struct sub_212C18_s3 *v9 = v8->f_40;
        struct sub_212C18_s1 *v10 = v9->f_0;
        char *v11 = v10->f_18;
        ((void (*)(void *))v11)(v9);
        p0->f_100 = 0;
    }
}

struct sub_213A20_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_213A20_s1 {
    char pad_0[0x54];
    struct sub_213A20_s0 *f_54;
};
struct sub_213A20_s2 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_213A20_s3 {
    char pad_0[0x14];
    struct sub_213A20_s1 *f_14;
};
struct sub_213A20_s4 {
    char pad_0[0x54];
    struct sub_213A20_s2 *f_54;
};
struct sub_213A20_s5 {
    char pad_0[0x14];
    struct sub_213A20_s3 *f_14;
    char pad_18[0xEC];
    struct sub_213A20_s4 *f_104;
    char pad_108[0x18];
    unsigned int f_120;
};

extern "C" {
extern void sub_11230(void *, void *, float, float, float);
}

extern "C" void sub_213A20(struct sub_213A20_s5 *p0)
{
    struct sub_213A20_s3 *v0 = p0->f_14;
    p0->f_120 = 6;
    struct sub_213A20_s1 *v1 = v0->f_14;
    struct sub_213A20_s0 *v2 = v1->f_54;
    char *v3 = v2->f_40;
    char *q0 = v3 + 0xC20;
    sub_11230(v1, q0, 0.0f, 1.0f, 0.05f);
    struct sub_213A20_s4 *v4 = p0->f_104;
    struct sub_213A20_s2 *v5 = v4->f_54;
    char *v6 = v5->f_40;
    char *q1 = v6 + 0x40;
    sub_11230(v4, q1, 0.0f, 1.0f, 0.05f);
    sub_212C18((struct sub_212C18_s8 *)p0);
}
