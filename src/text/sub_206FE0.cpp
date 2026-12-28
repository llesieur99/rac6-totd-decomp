/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with one test: it writes four fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_206FE0`
 * Address  : 0x00206FE0
 * Extent   : 0x00206FE0 .. 0x00207060 (128 bytes, 32 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 128 bytes at
 *            0x00206FE0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_206FE0.cpp
 *     disc: match: 128 bytes at 0x206FE0
 *
 * What the code does
 * ------------------
 * It moves its variable on. It tests `q0->f_8 == 0x33E`: when it holds,
 * it moves its variable on. It writes four fields.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The language.  The file is C++, as the game's own files are where
 *   this function lies: classes and their destructors are found all
 *   around it, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_206FE0_s0`, `struct sub_206FE0_s1`,
 *   `struct sub_206FE0_s2`, `struct sub_206FE0_s3`,
 *   `struct sub_206FE0_v0`, `struct sub_206FE0_vec4` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_206FE0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_206FE0_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_206FE0_vec4 sub_206FE0_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_206FE0_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_206FE0_v0 {
    char pad_0[0x90];
    struct sub_206FE0_vec4 f_90;
};

struct sub_206FE0_s0;
struct sub_206FE0_s1;
struct sub_206FE0_s2;
struct sub_206FE0_s3;
struct sub_206FE0_s0 {
    struct sub_206FE0_s3 *f_0;
    char pad_4[0x4];
    unsigned int f_8;
};
struct sub_206FE0_s1 {
    char pad_0[0x30];
    struct sub_206FE0_vec4 f_30;
};
struct sub_206FE0_s2 {
    char pad_0[0x4];
    struct sub_206FE0_s1 *f_4;
    char pad_8[0x5C];
    char *f_64;
    char pad_68[0x8];
    struct sub_206FE0_vec4 f_70;
    unsigned int f_80;
    float f_84;
    char pad_88[0x8];
    struct sub_206FE0_vec4 f_90;
};
struct sub_206FE0_s3 {
    unsigned int f_0;
    float f_4;
};

extern "C" void sub_206FE0(struct sub_206FE0_s2 *p0)
{
    struct sub_206FE0_s3 *x0;
    char *v0 = p0->f_64;
    struct sub_206FE0_s0 *q0 = (struct sub_206FE0_s0 *)(v0 + 0x154C);
    x0 = 0;
    if (q0->f_8 == 0x33E) {
        struct sub_206FE0_s3 *v1 = q0->f_0;
        x0 = v1;
    }
    struct sub_206FE0_s1 *v2 = p0->f_4;
    p0->f_80 = x0->f_0;
    p0->f_84 = x0->f_4;
    p0->f_90 = sub_206FE0_vec4(0.0f, 0.0f, 0.0f, 0.0f);
    p0->f_70 = v2->f_30;
}
