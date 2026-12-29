/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_1AB28` calls `sub_1AA68`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_1AA68`
 * Address  : 0x0001AA68
 * Extent   : 0x0001AA68 .. 0x0001AABC (84 bytes, 21 instructions)
 * Symbol   : `sub_1AB28`
 * Address  : 0x0001AB28
 * Extent   : 0x0001AB28 .. 0x0001ACF0 (456 bytes, 114 instructions)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_1DD50`, at 0x0001DD50 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008881C4, 0x008881D0, 0x008881D4, 0x008881D8 (disc),
 *            the slots of the four TOC entries the file reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 540 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_1AA68.cpp
 *     disc: match: 84 bytes at 0x1AA68, and its TOC entries at 0x8881C4,
 *       0x8881D0, 0x8881D4, 0x8881D8
 *     disc: match: 456 bytes at 0x1AB28, and its TOC entries at 0x8881C4,
 *       0x8881D0, 0x8881D4, 0x8881D8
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
 * * `sub_1AA68`.  It calls the function whose pointer is the 32-bit field
 *   at 0x24 of the object pointed to by the pointer at 0x0 of the object
 *   pointed to by the pointer at 0x10 of its first argument, and passes
 *   it two arguments: the 32-bit field at 0x10 of its first argument and
 *   0x6C. It writes the float constant 1.0 into the float field at 0x4 of
 *   the object the first call returns.
 * * `sub_1AB28`.  It calls `sub_1DD50`. It tests `r0 == 0`: when it
 *   holds, it calls `sub_11330` and `sub_14000` and `sub_BEE48` and a
 *   function through a pointer and `sub_137E0` and `sub_11070`; otherwise
 *   it calls `sub_1AA68` and returns `1`. It returns an `int`.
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

struct sub_1AB28_s0;
struct sub_1AB28_s1;
struct sub_1AB28_s2;
struct sub_1AB28_s3;
struct sub_1AB28_s4;
struct sub_1AB28_s5;
struct sub_1AB28_s6;
extern "C" {
void sub_1AA68(char *p0);
int sub_1AB28(struct sub_1AB28_s6 *p0);
}

extern "C" void sub_1AA68(char *p0)
{
    char *v0 = *(char *const *)((char *)p0 + 0x10);
    char *v1 = *(char *const *)v0;
    char *v2 = *(char *const *)(v1 + 0x24);
    char *r0 = ((char * (*)(void *, int))v2)(v0, 0x6C);
    *(float *)(r0 + 0x4) = 1.0f;
}

struct sub_1AB28_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
};

struct sub_1AB28_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_1AB28_s1 {
    char pad_0[0x4];
    float f_4;
};
struct sub_1AB28_s2 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_1AB28_s3 {
    char pad_0[0x24];
    char *f_24;
};
struct sub_1AB28_s4 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_1AB28_s5 {
    struct sub_1AB28_s3 *f_0;
    char pad_4[0x10];
    unsigned int f_14;
};
struct sub_1AB28_s6 {
    char pad_0[0x10];
    struct sub_1AB28_s5 *f_10;
    char pad_14[0x14];
    float f_28;
};

extern "C" {
extern struct sub_1AB28_s2 g_10731D00[];
extern char g_10731DA0[];
extern void sub_11070(void *, void *);
extern unsigned char sub_11330(unsigned int);
extern void sub_137E0(void *, int);
extern unsigned char sub_14000(void *, void *, float);
extern unsigned char sub_1DD50(unsigned int);
extern int sub_BEE48(void *, int, int);
}

extern "C" int sub_1AB28(struct sub_1AB28_s6 *p0)
{
    struct sub_1AB28_l1 l1;
    char l0[16];
    unsigned char r0 = sub_1DD50((unsigned int)p0->f_10);
    if (r0 == 0) {
        struct sub_1AB28_s0 *q0 = (struct sub_1AB28_s0 *)((char *)p0 + 0x1C);
        unsigned int v0 = q0->f_0;
        switch (v0) {
        case 0: {
            struct sub_1AB28_s4 *v1 = (struct sub_1AB28_s4 *)p0->f_10;
            unsigned char r1 = sub_11330(v1->f_14);
            if (0 != r1) {
                p0->f_28 = 3.0f;
                q0->f_0 = 1;
                q0->f_8 = 1;
                q0->f_4 = g_10731D00->f_b4;
            }
            return 0;
        }
        case 1: {
            char *q1 = (char *)p0 + 0x28;
            unsigned char r2 = sub_14000(g_10731DA0, q1, 1.0f);
            if (r2 != 0) {
                struct sub_1AB28_s5 *v2 = p0->f_10;
                unsigned char r3 = sub_BEE48(v2, 0x499, 1);
                if (r3 != 0) {
                    struct sub_1AB28_s3 *v3 = v2->f_0;
                    char *v4 = v3->f_24;
                    struct sub_1AB28_s1 *r4 =
                        (struct sub_1AB28_s1 *)(((char
                                * (*)(void *, int))v4)(v2, 0x6C));
                    r4->f_4 = 1.0f;
                    sub_137E0(&l1, 0x85);
                    l1.f_0 = v2->f_14;
                    l1.f_64 = v0;
                    sub_11070(l0, &l1);
                    return 1;
                } else {
                    return 0;
                }
            } else {
                return 0;
            }
        }
        default:
            return 0;
        }
    } else {
        sub_1AA68((char *)p0);
        return 1;
    }
}
