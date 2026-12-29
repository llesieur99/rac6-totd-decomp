/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor with three tests: it returns a value it reads or computes.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_168220`
 * Address  : 0x00168220
 * Extent   : 0x00168220 .. 0x00168328 (264 bytes, 66 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 264 bytes at
 *            0x00168220 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_168220.cpp
 *     disc: match: 264 bytes at 0x168220
 *
 * What the code does
 * ------------------
 * It tests `p1->f_44 == p2 || p1->f_48 == p2`: when it holds, it returns
 * `out`; otherwise it tests again and returns `out`. It returns a
 * `struct sub_168220_vec4`.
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
 * * The returned structure.  The function returns
 *   `struct sub_168220_vec4`: GCC passes the address the caller receives
 *   it at as a hidden first argument, in `r3`, and gives that place to
 *   the local every `return` names.  It extends the address first and
 *   copies it back last, as the disc does; it extends one the function
 *   takes and returns last (docs/COMPILER.md, a structure returned in
 *   memory).  Its fields' types are those the code writes; its name is
 *   not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_168220_s0`, `struct sub_168220_s1`,
 *   `struct sub_168220_s2`, `struct sub_168220_s3`,
 *   `struct sub_168220_s4` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The name.  `sub_168220` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_168220_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_168220_vec4 sub_168220_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_168220_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_168220_s0;
struct sub_168220_s1;
struct sub_168220_s2;
struct sub_168220_s3;
struct sub_168220_s4;
struct sub_168220_s0 {
    char pad_0[0x20];
    struct sub_168220_vec4 f_20;
};
struct sub_168220_s1 {
    char pad_0[0x20];
    struct sub_168220_vec4 f_20;
};
struct sub_168220_s2 {
    unsigned long long f_0;
    unsigned long long f_8;
};
struct sub_168220_s3 {
    unsigned long long f_0;
    unsigned long long f_8;
};
struct sub_168220_s4 {
    char pad_0[0x4];
    struct sub_168220_s3 *f_4;
    char pad_8[0x3C];
    unsigned int f_44;
    unsigned int f_48;
    unsigned int f_4c;
    unsigned int f_50;
};

extern "C" struct sub_168220_vec4 sub_168220(struct sub_168220_s4 *p1, int p2)
{
    struct sub_168220_vec4 out;
    if (p1->f_44 == p2 || p1->f_48 == p2) {
        struct sub_168220_s1 *v0 = (struct sub_168220_s1 *)p1->f_4;
        out = v0->f_20;
        return out;
    } else {
        if (!(p1->f_4c != p2)) {
            struct sub_168220_s2 *v3 = (struct sub_168220_s2 *)p1->f_4;
            out = *(struct sub_168220_vec4 const *)((char *)v3);
        } else {
            if (!(p1->f_50 != p2)) {
                struct sub_168220_s3 *v2 = p1->f_4;
                struct sub_168220_vec4 s0 =
                    *(struct sub_168220_vec4 const *)((char *)v2);
                out = sub_168220_vec4(-s0.x, -s0.y, -s0.z, -s0.w);
            } else {
                struct sub_168220_s0 *v1 = (struct sub_168220_s0 *)p1->f_4;
                out = v1->f_20;
            }
        }
        return out;
    }
}
