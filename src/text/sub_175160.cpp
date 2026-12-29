/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with one test: it writes one field.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_175160`
 * Address  : 0x00175160
 * Extent   : 0x00175160 .. 0x00175200 (160 bytes, 40 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 160 bytes at
 *            0x00175160 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_175160.cpp
 *     disc: match: 160 bytes at 0x175160
 *
 * What the code does
 * ------------------
 * It tests `p0->f_74 == 0`: when it holds, it writes one field.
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
 * * The flag.  `-frename-registers` is the file's: the leaf's values sit
 *   in the registers the renaming pass gives them, and the same source
 *   without the flag fails (docs/COMPILER.md, the link register).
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
 *   `struct sub_175160_s0`, `struct sub_175160_s1`,
 *   `struct sub_175160_s2`, `struct sub_175160_s3`,
 *   `struct sub_175160_s4`, `struct sub_175160_v0`,
 *   `struct sub_175160_vec4_fffi` stand for what a pointer points to:
 *   only the fields the code reaches are written, at their offsets, named
 *   by them, with padding between them; the rest of the layout is
 *   unknown.  The code reaches the fields through the structure because
 *   the compiler then keeps each field's offset in the load or store that
 *   uses it, as the disc does; a byte pointer plus an offset makes it
 *   compute the address apart when the code reaches the same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The name.  `sub_175160` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_175160_vec4_fffi {
    float x;
    float y;
    float z;
    unsigned int w;
} __attribute__((aligned(16)));

static inline struct sub_175160_vec4_fffi sub_175160_vec4_fffi(float x,
                                                               float y,
                                                               float z,
                                                               unsigned int w)
{
    struct sub_175160_vec4_fffi v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_175160_v0 {
    char pad_0[0x30];
    struct sub_175160_vec4_fffi f_30;
};

struct sub_175160_s0;
struct sub_175160_s1;
struct sub_175160_s2;
struct sub_175160_s3;
struct sub_175160_s4;
struct sub_175160_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_175160_s1 {
    float f_0;
    float f_4;
    float f_8;
    unsigned int f_c;
};
struct sub_175160_s2 {
    char pad_0[0x30];
    struct sub_175160_vec4_fffi f_30;
};
struct sub_175160_s3 {
    char pad_0[0x14];
    struct sub_175160_s2 *f_14;
};
struct sub_175160_s4 {
    char pad_0[0x10];
    struct sub_175160_s3 *f_10;
    char pad_14[0x60];
    unsigned int f_74;
    char pad_78[0x28];
    float f_a0;
    float f_a4;
};

extern "C" void sub_175160(struct sub_175160_s4 *p0)
{
    struct sub_175160_s1 *q1 = (struct sub_175160_s1 *)((char *)p0 + 0x90);
    if (p0->f_74 == 0) {
        struct sub_175160_s3 *v0 = p0->f_10;
        struct sub_175160_s2 *v1 = v0->f_14;
        v1->f_30 = sub_175160_vec4_fffi((((p0->f_a0 / p0->f_a4) * (((struct
            sub_175160_s0 *)(struct sub_175160_s0 *)((char *)p0 + 0x80))->f_0
            - q1->f_0)) + q1->f_0), (((p0->f_a0 / p0->f_a4) * (((struct
            sub_175160_s0 *)(struct sub_175160_s0 *)((char *)p0 + 0x80))->f_4
            - q1->f_4)) + q1->f_4), (((p0->f_a0 / p0->f_a4) * (((struct
            sub_175160_s0 *)(struct sub_175160_s0 *)((char *)p0 + 0x80))->f_8
            - q1->f_8)) + q1->f_8), q1->f_c);
    }
}
