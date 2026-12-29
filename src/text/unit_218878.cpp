/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_219500` calls `sub_218878`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_218878`
 * Address  : 0x00218878
 * Extent   : 0x00218878 .. 0x00218938 (192 bytes, 48 instructions)
 * Symbol   : `sub_219500`
 * Address  : 0x00219500
 * Extent   : 0x00219500 .. 0x002196C0 (448 bytes, 112 instructions)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_114F0`, at 0x000114F0 (disc)
 * Callee   : `sub_11520`, at 0x00011520 (disc)
 * Callee   : `sub_120F0`, at 0x000120F0 (disc)
 * Callee   : `sub_123A0`, at 0x000123A0 (disc)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_12C70`, at 0x00012C70 (disc)
 * Callee   : `sub_12E40`, at 0x00012E40 (disc)
 * Callee   : `sub_13200`, at 0x00013200 (disc)
 * Callee   : `sub_13670`, at 0x00013670 (disc)
 * Callee   : `sub_13860`, at 0x00013860 (disc)
 * Callee   : `sub_13930`, at 0x00013930 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008969D4, 0x008969E8, 0x008969F0 (disc),
 *            the slots of the three TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 640 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_218878.cpp
 *     disc: match: 192 bytes at 0x218878, and its TOC entries at 0x8969D4,
 *       0x8969E8, 0x8969F0
 *     disc: match: 448 bytes at 0x219500, and its TOC entries at 0x8969D4,
 *       0x8969E8, 0x8969F0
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
 * * `sub_218878`.  It tests `p0->f_28 < f0`: when it holds, it tests
 *   again.
 * * `sub_219500`.  It calls `sub_11520`. It tests
 *   `r0 != 0 && (r0->f_30)->f_0 == p0->f_7c`: when it holds, it calls
 *   `sub_10DC0` and tests again. It calls `sub_12B60` and `sub_218878`
 *   and `sub_114F0`. It tests `r3 != 0`: when it holds, it calls
 *   `sub_12E40`.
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
 *   and uses.  A routine of the file a caller hands more arguments than
 *   it reads - `sub_218878` - takes them all: a parameter the code does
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

struct sub_218878_s0;
struct sub_218878_s1;
struct sub_218878_s2;
struct sub_219500_s0;
struct sub_219500_s1;
struct sub_219500_s10;
struct sub_219500_s2;
struct sub_219500_s3;
struct sub_219500_s4;
struct sub_219500_s5;
struct sub_219500_s6;
struct sub_219500_s7;
struct sub_219500_s8;
struct sub_219500_s9;
extern "C" {
void sub_218878(struct sub_218878_s2 *p0, unsigned int p1, float f0);
void sub_219500(struct sub_219500_s10 *p0);
}

struct sub_218878_s0 {
    struct sub_218878_s1 *f_0;
};
struct sub_218878_s1 {
    char pad_0[0x4C];
    char *f_4c;
};
struct sub_218878_s2 {
    char pad_0[0x14];
    char *f_14;
    char pad_18[0x10];
    float f_28;
    float f_2c;
    unsigned int f_30;
};

extern "C" {
extern char *sub_11520(void *);
}

extern "C" void sub_218878(struct sub_218878_s2 *p0, unsigned int p1, float f0)
{
    unsigned int x0;
    if (p0->f_28 < f0) {
        if (p0->f_2c > f0 || p0->f_30 != 0) {
            char *v0 = p0->f_14;
            char *q0 = v0 + 0x1E00;
            struct sub_218878_s0 *r0 = (struct sub_218878_s0 *)(sub_11520(q0));
            struct sub_218878_s1 *v1 = r0->f_0;
            char *v2 = v1->f_4c;
            ((void (*)(void *, int, int, int))v2)(r0, 0, 1, 0);
            x0 = 0;
            if (p0->f_2c > f0) {
                x0 = 1;
            }
            p0->f_30 = x0;
        }
    }
}

struct sub_219500_s0 {
    char pad_0[0x14];
    struct sub_219500_s3 *f_14;
    char pad_18[0x18];
    struct sub_219500_s4 *f_30;
};
struct sub_219500_s1 {
    char pad_0[0x10];
    float f_10;
};
struct sub_219500_s10 {
    char pad_0[0x4];
    struct sub_219500_s9 *f_4;
    char pad_8[0xC];
    struct sub_219500_s8 *f_14;
    char pad_18[0x4];
    unsigned int f_1c;
    char pad_20[0x5C];
    unsigned int f_7c;
    unsigned int f_80;
};
struct sub_219500_s2 {
    unsigned short f_0;
};
struct sub_219500_s3 {
    char pad_0[0x54];
    struct sub_219500_s5 *f_54;
};
struct sub_219500_s4 {
    unsigned int f_0;
};
struct sub_219500_s5 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_219500_s6 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_219500_s7 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_219500_s8 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_219500_s9 {
    char pad_0[0x94];
    unsigned int f_94;
};

extern "C" {
extern int sub_10DC0(void *);
extern void sub_11230(void *, void *, float, float, float);
extern unsigned char sub_114F0(unsigned int, int);
extern char *sub_11520(void *);
extern char *sub_120F0(void *);
extern char *sub_123A0(unsigned int);
extern float sub_12B60(unsigned int);
extern char *sub_12C70(void *);
extern void sub_12E40(unsigned int, int, float);
extern char *sub_13200(void *);
extern char *sub_13670(void *);
extern float sub_13860(void *);
extern void sub_13930(unsigned int, void *, void *, void *);
}

extern "C" void sub_219500(struct sub_219500_s10 *p0)
{
    char *v0 = (char *)p0->f_14;
    char *q0 = v0 + 0x1E00;
    struct sub_219500_s0 *r0 = (struct sub_219500_s0 *)(sub_11520(q0));
    if (r0 != 0 && (r0->f_30)->f_0 == p0->f_7c) {
        struct sub_219500_s3 *v1 = r0->f_14;
        int r5 = sub_10DC0(v1);
        if (p0->f_80 != r5) {
            char *r6 = sub_123A0((unsigned int)p0->f_4);
            char *r7 = sub_120F0(r6);
            struct sub_219500_s2 *r8 = (struct sub_219500_s2 *)(sub_13200(r7));
            if (r8->f_0 == p0->f_1c) {
                float r9 = sub_13860(r6);
                struct sub_219500_s1 *r10 =
                    (struct sub_219500_s1 *)(sub_13670(r7));
                if (!(r10->f_10 <= r9)) {
                    char *v2 = (char *)p0->f_4;
                    char *r11 = sub_12C70(v2);
                    struct sub_219500_s5 *v3 = v1->f_54;
                    sub_11230(v1,
                              (void *)((p0->f_80 << 5) + v3->f_40),
                              0.0f,
                              1.0f,
                              0.05f);
                    char *r13 = sub_12C70(v1);
                    struct sub_219500_s9 *v4 = p0->f_4;
                    sub_13930(v4->f_94, r11, r13, v1);
                }
            }
        }
    }
    struct sub_219500_s6 *v5 = (struct sub_219500_s6 *)p0->f_14;
    float r1 = sub_12B60(v5->f_14);
    sub_218878((struct sub_218878_s2 *)p0, (unsigned int)p0->f_14, r1);
    struct sub_219500_s7 *v6 = (struct sub_219500_s7 *)p0->f_14;
    unsigned char r3 = sub_114F0(v6->f_14, 0);
    if (r3 != 0) {
        struct sub_219500_s8 *v7 = p0->f_14;
        sub_12E40(v7->f_14, 0, 0.05f);
    }
}
