/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_691B10` calls `sub_6918B8`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_6918B8`
 * Address  : 0x006918B8
 * Extent   : 0x006918B8 .. 0x00691B10 (600 bytes, 150 instructions)
 * Symbol   : `sub_691B10`
 * Address  : 0x00691B10
 * Extent   : 0x00691B10 .. 0x00691B34 (36 bytes, 9 instructions)
 * Callee   : `sub_63E060`, at 0x0063E060 (disc)
 * Callee   : `sub_63F428`, at 0x0063F428 (disc)
 * Callee   : `sub_641370`, at 0x00641370 (disc)
 * Callee   : `sub_641458`, at 0x00641458 (disc)
 * Callee   : `sub_641670`, at 0x00641670 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 636 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_6918B8.cpp
 *     disc: match: 600 bytes at 0x6918B8
 *     disc: match: 36 bytes at 0x691B10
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
 * * `sub_6918B8`.  It calls `sub_641458` and `sub_641670` and writes one
 *   field. It tests `p1 != 0`: when it holds, it calls `sub_63F428` and
 *   writes one field; otherwise it calls `sub_641370` and `sub_63E060`,
 *   writes one field and tests again.
 * * `sub_691B10`.  It calls `sub_6918B8` and writes one field.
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

struct sub_6918B8_s0;
struct sub_6918B8_s1;
struct sub_6918B8_s2;
struct sub_6918B8_s3;
struct sub_691B10_s0;
struct sub_691B10_s1;
extern "C" {
void sub_6918B8(struct sub_6918B8_s3 *p0, int n_p1);
void sub_691B10(struct sub_691B10_s1 *p0, int p1);
}

struct sub_6918B8_l2 {
    unsigned int f_0;
};

struct sub_6918B8_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_6918B8_vec4 sub_6918B8_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_6918B8_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_6918B8_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_6918B8_s1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_6918B8_s2 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_6918B8_s3 {
    char pad_0[0x4];
    char *f_4;
    char pad_8[0x18];
    unsigned int f_20;
    unsigned int f_24;
    char pad_28[0x10];
    unsigned int f_38;
};

extern "C" {
extern unsigned char sub_63E060(struct sub_6918B8_vec4 *,
                                struct sub_6918B8_vec4 *,
                                float,
                                void *);
extern struct sub_6918B8_l2 sub_63F428(struct sub_6918B8_vec4 *,
                                       struct sub_6918B8_vec4 *,
                                       float,
                                       void *);
extern unsigned int sub_641370(void);
extern void sub_641458(void *);
extern void sub_641670(void *, int, int, int);
}

extern "C" void sub_6918B8(struct sub_6918B8_s3 *p0, int n_p1)
{
    char *p1 = (char *)n_p1;
    struct sub_6918B8_vec4 l0;
    struct sub_6918B8_vec4 l1;
    struct sub_6918B8_l2 l2;
    char *v0 = p0->f_4;
    struct sub_6918B8_s2 *q0 = (struct sub_6918B8_s2 *)((char *)p0 + 0x10);
    struct sub_6918B8_s0 *q2 = (struct sub_6918B8_s0 *)(v0 + 0x10);
    struct sub_6918B8_s1 *q1 = (struct sub_6918B8_s1 *)(v0 + 0x40);
    char *q3 = (char *)p0 + 0x24;
    l0 =
        sub_6918B8_vec4(((q2->f_0 * q1->f_0) + q0->f_0),
                        ((q2->f_0 * q1->f_4) + q0->f_4),
                        ((q2->f_0 * q1->f_8) + q0->f_8),
                        ((q2->f_0 * q1->f_c) + q0->f_c));
    l1 =
        sub_6918B8_vec4(((q2->f_4 * q1->f_0) + q0->f_0),
                        ((q2->f_4 * q1->f_4) + q0->f_4),
                        ((q2->f_4 * q1->f_8) + q0->f_8),
                        ((q2->f_4 * q1->f_c) + q0->f_c));
    sub_641458(q3);
    sub_641670(q3, 0, 0, 0);
    p0->f_38 = (unsigned int)(v0 + 0x2C);
    if (p1 != 0) {
        l2 = sub_63F428(&l0, &l1, q2->f_8, q3);
        p0->f_20 = l2.f_0;
    } else {
        unsigned int r3 = sub_641370();
        p0->f_24 = r3;
        unsigned char r4 = sub_63E060(&l0, &l1, q2->f_8, q3);
        if (r4 != 0) {
            p0->f_20 = -1;
        } else {
            sub_641458(q3);
            p0->f_20 = -1;
        }
    }
}

struct sub_691B10_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_691B10_s0 {
    char pad_0[0x60];
    struct sub_691B10_vec4 f_60;
};
struct sub_691B10_s1 {
    char pad_0[0x4];
    struct sub_691B10_s0 *f_4;
    char pad_8[0x8];
    struct sub_691B10_vec4 f_10;
};


extern "C" void sub_691B10(struct sub_691B10_s1 *p0, int p1)
{
    struct sub_691B10_s0 *v0 = p0->f_4;
    p0->f_10 = v0->f_60;
    sub_6918B8((struct sub_6918B8_s3 *)p0, p1);
}
