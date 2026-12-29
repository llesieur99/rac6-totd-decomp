/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Five functions of one source file: `sub_46A4E0` calls `sub_46A3C8`;
 * `sub_46A9E8` calls `sub_46A3C8`; `sub_46AE08` calls `sub_46A3C8`;
 * `sub_46C498` calls `sub_46A3C8`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_46A3C8`
 * Address  : 0x0046A3C8
 * Extent   : 0x0046A3C8 .. 0x0046A420 (88 bytes, 22 instructions)
 * Symbol   : `sub_46A4E0`
 * Address  : 0x0046A4E0
 * Extent   : 0x0046A4E0 .. 0x0046A640 (352 bytes, 88 instructions)
 * Symbol   : `sub_46A9E8`
 * Address  : 0x0046A9E8
 * Extent   : 0x0046A9E8 .. 0x0046AAB0 (200 bytes, 50 instructions)
 * Symbol   : `sub_46AE08`
 * Address  : 0x0046AE08
 * Extent   : 0x0046AE08 .. 0x0046AF58 (336 bytes, 84 instructions)
 * Symbol   : `sub_46C498`
 * Address  : 0x0046C498
 * Extent   : 0x0046C498 .. 0x0046C540 (168 bytes, 42 instructions)
 * Callee   : `sub_24EE28`, at 0x0024EE28 (disc)
 * Callee   : `sub_24F208`, at 0x0024F208 (disc)
 * Callee   : `sub_251F98`, at 0x00251F98 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A5FC8, 0x008A5FCC, 0x008A5FD4 (disc),
 *            the slots of the three TOC entries the file reads
 * Global   : `g_103698E0`, at 0x103698E0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 1144 bytes of
 *            the five functions are reproduced at their addresses, and
 *            the linked TOC entries hold what the disc's hold at their
 *            slots.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_46A3C8.cpp
 *     disc: match: 88 bytes at 0x46A3C8, and its TOC entries at 0x8A5FC8,
 *       0x8A5FCC, 0x8A5FD4
 *     disc: match: 352 bytes at 0x46A4E0, and its TOC entries at 0x8A5FC8,
 *       0x8A5FCC, 0x8A5FD4
 *     disc: match: 200 bytes at 0x46A9E8, and its TOC entries at 0x8A5FC8,
 *       0x8A5FCC, 0x8A5FD4
 *     disc: match: 336 bytes at 0x46AE08, and its TOC entries at 0x8A5FC8,
 *       0x8A5FCC, 0x8A5FD4
 *     disc: match: 168 bytes at 0x46C498, and its TOC entries at 0x8A5FC8,
 *       0x8A5FCC, 0x8A5FD4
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
 * * `sub_46A3C8`.  It tests `g_1064FC80->f_10 >= (v0->f_58 & 0xFFFF)`:
 *   when it holds, it returns a value; otherwise it returns `0`. It
 *   returns a `void *`.
 * * `sub_46A4E0`.  It calls `sub_46A3C8`. It tests `r0 == 0`: when it
 *   holds, it calls a function through a pointer and returns `l0`. It
 *   returns a `struct sub_46A4E0_vec4`.
 * * `sub_46A9E8`.  It calls `sub_46A3C8`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_251F98` and tests again. It returns a
 *   `struct sub_46A9E8_vec4`.
 * * `sub_46AE08`.  It calls `sub_46A3C8`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_251F98` and tests again. It returns a
 *   `struct sub_46AE08_vec4`.
 * * `sub_46C498`.  It calls `sub_46A3C8`. It tests a condition: when it
 *   holds, it returns `0`; otherwise it calls `sub_24EE28` and returns
 *   `r2`. It returns a `char *`.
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
 *   it fails (each of its functions differs).
 * * The language.  The file is C++, as the game's own files are where
 *   these functions lie (docs/COMPILER.md, the language of the game's
 *   files), and the code agrees: the condition of a C++ `if` is a `bool`,
 *   and the compiler lays the tests out as the disc has them; the same
 *   `if` in C gives other bytes.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime; it is not measured on the code.
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (two of its five functions differ).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A parameter `sub_46A9E8` and `sub_46AE08` hands unchanged
 *   to a routine of the file has the type of the routine's parameter: as
 *   an integer, the compiler would extend it at the call, which the disc
 *   does not do.  `sub_46A3C8` returns `void *`: each caller of the file
 *   takes its result as a pointer, and an integer converted to a pointer
 *   in the caller is tested as the integer, on which the compiler lays
 *   out the branch otherwise than the disc.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_46A3C8_s0;
struct sub_46A3C8_s1;
struct sub_46A3C8_s2;
struct sub_46A4E0_s0;
struct sub_46A4E0_s1;
struct sub_46A4E0_s2;
struct sub_46A4E0_s3;
struct sub_46A9E8_s0;
struct sub_46A9E8_s1;
struct sub_46C498_s0;
struct sub_46C498_s1;
struct sub_46C498_s2;
struct sub_46A4E0_vec4;
struct sub_46A9E8_vec4;
struct sub_46AE08_vec4;
extern "C" {
void *sub_46A3C8(struct sub_46A3C8_s2 *p0);
struct sub_46A4E0_vec4 sub_46A4E0(struct sub_46A4E0_s3 *p1, int p2);
struct sub_46A9E8_vec4 sub_46A9E8(struct sub_46A3C8_s2 *p1);
struct sub_46AE08_vec4 sub_46AE08(struct sub_46A3C8_s2 *p1);
char *sub_46C498(struct sub_46C498_s2 *p0);
}

struct sub_46A3C8_s0 {
    unsigned int f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
struct sub_46A3C8_s1 {
    char pad_0[0x58];
    unsigned int f_58;
};
struct sub_46A3C8_s2 {
    char pad_0[0x14];
    struct sub_46A3C8_s1 *f_14;
};

extern "C" {
extern struct sub_46A3C8_s0 g_1064FC80[];
}

extern "C" void *sub_46A3C8(struct sub_46A3C8_s2 *p0)
{
    struct sub_46A3C8_s1 *v0 = p0->f_14;
    if (g_1064FC80->f_10 >= (v0->f_58 & 0xFFFF)) {
        return (void *)(((((v0->f_58 & 0xFFFF) * 0x180) + g_1064FC80->f_0)
                & (~((int)((*(const unsigned int *)((((v0->f_58 & 0xFFFF)
                * 0x180) + g_1064FC80->f_0) + 0x64) - v0->f_58)
                | (v0->f_58
                - *(const unsigned int *)((((v0->f_58 & 0xFFFF) * 0x180)
                + g_1064FC80->f_0) + 0x64))) >> 0x1F))));
    } else {
        return 0;
    }
}

struct sub_46A4E0_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_46A4E0_vec4 sub_46A4E0_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_46A4E0_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_46A4E0_s0 {
    float f_0;
    float f_4;
    float f_8;
    char pad_c[0x4];
    float f_10;
    float f_14;
    float f_18;
    char pad_1c[0x4];
    float f_20;
    float f_24;
    float f_28;
    char pad_2c[0x4];
    float f_30;
    float f_34;
    float f_38;
};
struct sub_46A4E0_s1 {
    char pad_0[0x10];
    float f_10;
    float f_14;
    float f_18;
};
struct sub_46A4E0_s2 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_46A4E0_s3 {
    struct sub_46A4E0_s2 *f_0;
};

extern "C" {
extern struct sub_46A4E0_s1 g_103698E0[];
}

extern "C" struct sub_46A4E0_vec4 sub_46A4E0(struct sub_46A4E0_s3 *p1, int p2)
{
    struct sub_46A4E0_vec4 l0;
    struct sub_46A4E0_s0 *r0 =
        (struct sub_46A4E0_s0 *)(sub_46A3C8((struct sub_46A3C8_s2 *)p1));
    if (r0 == 0) {
        struct sub_46A4E0_s2 *v0 = p1->f_0;
        char *v1 = v0->f_58;
        ((void (*)(struct sub_46A4E0_vec4 *, void *, void *))v1)(&l0,
         p1,
         (void *)p2);
        return l0;
    }
    return sub_46A4E0_vec4((((g_103698E0->f_18 * r0->f_20)
            + ((g_103698E0->f_10 * r0->f_0) + (g_103698E0->f_14 * r0->f_10)))
            + r0->f_30), (((g_103698E0->f_18 * r0->f_24)
            + ((g_103698E0->f_10 * r0->f_4) + (g_103698E0->f_14 * r0->f_14)))
            + r0->f_34), (((g_103698E0->f_18 * r0->f_28)
            + ((g_103698E0->f_10 * r0->f_8) + (g_103698E0->f_14 * r0->f_18)))
            + r0->f_38), 1.0f);
}

struct sub_46A9E8_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_46A9E8_vec4 sub_46A9E8_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_46A9E8_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_46A9E8_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_46A9E8_s1 {
    char pad_0[0xC0];
    struct sub_46A9E8_vec4 f_c0;
};

extern "C" {
extern char *sub_251F98(unsigned int, int);
}

extern "C" struct sub_46A9E8_vec4 sub_46A9E8(struct sub_46A3C8_s2 *p1)
{
    struct sub_46A9E8_s0 *r0 = (struct sub_46A9E8_s0 *)(sub_46A3C8(p1));
    if (r0 != 0) {
        struct sub_46A9E8_s1 *r1 =
            (struct sub_46A9E8_s1 *)(sub_251F98(r0->f_40, 0xDA));
        if (r1 != 0) {
            return r1->f_c0;
        }
    }
    return sub_46A9E8_vec4(0.0f, 0.0f, 0.0f, 0.0f);
}

struct sub_46AE08_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_46AE08_vec4 sub_46AE08_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_46AE08_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

extern "C" {
extern char *sub_251F98(unsigned int, int);
}

extern "C" struct sub_46AE08_vec4 sub_46AE08(struct sub_46A3C8_s2 *p1)
{
    char *r0 = (char *)(sub_46A3C8(p1));
    if (r0 != 0) {
        char *r1 = sub_251F98(*(const unsigned int *)(r0 + 0x40), 0xDA);
        char *q1 = r1 + 0xF0;
        char *q0 = r1 + 0xC0;
        if (r1 != 0) {
            return sub_46AE08_vec4((*(const float *)q1
                    + *(const float *)q0), (*(const float *)(q1 + 0x4)
                    + *(const float *)(q0 + 0x4)), (*(const float *)(q1 + 0x8)
                    + *(const float *)(q0 + 0x8)), (*(const float *)(q1 + 0xC)
                    + *(const float *)(q0 + 0xC)));
        }
    }
    return sub_46AE08_vec4(0.0f, 0.0f, 0.0f, 0.0f);
}

struct sub_46C498_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_46C498_s1 {
    char pad_0[0x64];
    unsigned int f_64;
};
struct sub_46C498_s2 {
    char pad_0[0x14];
    struct sub_46C498_s1 *f_14;
};

extern "C" {
extern char *sub_24EE28(void *, unsigned int);
extern unsigned char sub_24F208(void *, int);
}

extern "C" char *sub_46C498(struct sub_46C498_s2 *p0)
{
    struct sub_46C498_s0 *r0 =
        (struct sub_46C498_s0 *)(sub_46A3C8((struct sub_46A3C8_s2 *)p0));
    if (r0->f_40 == 0 || sub_24F208(r0->f_40, 0x416) == 0)
        goto e0;
    {
        struct sub_46C498_s1 *v0 = p0->f_14;
        char *v1 = r0->f_40;
        char *q0 = v1 + 0x1848;
        char *r2 = sub_24EE28(q0, v0->f_64);
        return r2;
    }
e0:
    return 0;
}
