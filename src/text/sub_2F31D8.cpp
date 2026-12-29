/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls `sub_24ECB8`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_2F31D8`
 * Address  : 0x002F31D8
 * Extent   : 0x002F31D8 .. 0x002F32D0 (248 bytes, 62 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24ECB8`, at 0x0024ECB8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x0089FB5C, 0x0089FB64 (disc),
 *            the slots of the two TOC entries it reads
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 248 bytes at
 *            0x002F31D8 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entries at their slots and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_2F31D8.cpp
 *     disc: match: 248 bytes at 0x2F31D8, and its TOC entries at 0x89FB5C,
 *       0x89FB64
 *
 * What the code does
 * ------------------
 * It calls `sub_24ECB8`. It tests `r0 == 0`: when it holds, it returns
 * `0`; otherwise it returns `1`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.  `sub_24ECB8` is not a function of the game but a TOC-adjusting
 * stub the linker put between the functions: the call goes through it,
 * and the link step writes the TOC restore after the call, as the disc
 * has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lwz r3,-0x3BC(r2)`; they do not follow each other.  The compiler
 * writes a file's entries in the order of their first use, so other
 * functions of the game's file read the entries between them first.  The
 * base is the module descriptor's for this function - one of the disc's
 * three - and the gate checks it; each slot is the base plus a
 * displacement of the code, the `Slots` line.  The gate compiles the file
 * to the compiler's assembly, gives each entry (`.tc32`) a section of its
 * own, and links each at the slot of the `Slots` line that holds its
 * value on the disc, one slot each; the SDK's linker computes the
 * displacements from the base, which it takes 0x8000 past the start of
 * the output's `.got`.  The bytes of the entries are compared too: an
 * entry that holds the address of a global is relocated to the global,
 * which the link places at its disc address; an entry that holds a
 * constant is the constant itself, so the literal of the source is
 * checked bit for bit.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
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
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_2F31D8_s0`, `struct sub_2F31D8_v0`,
 *   `struct sub_2F31D8_vec4_fffi` stand for what a pointer points to:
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
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_2F31D8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_2F31D8_vec4_fffi {
    float x;
    float y;
    float z;
    unsigned int w;
} __attribute__((aligned(16)));

static inline struct sub_2F31D8_vec4_fffi sub_2F31D8_vec4_fffi(float x,
                                                               float y,
                                                               float z,
                                                               unsigned int w)
{
    struct sub_2F31D8_vec4_fffi v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_2F31D8_v0 {
    char pad_0[0x30];
    struct sub_2F31D8_vec4_fffi f_30;
};

struct sub_2F31D8_s0;
struct sub_2F31D8_s0 {
    char pad_0[0x14];
    char *f_14;
    char pad_18[0x60];
    float f_78;
    float f_7c;
};

extern "C" {
extern char g_10731DA0[];
extern unsigned char sub_24ECB8(void *, void *, float);
}

extern "C" int sub_2F31D8(struct sub_2F31D8_s0 *p0)
{
    char *q0 = (char *)p0 + 0x7C;
    unsigned char r0 = sub_24ECB8(g_10731DA0, q0, 1.0f);
    char *q1 = (char *)p0 + 0x40;
    char *q2 = (char *)p0 + 0x50;
    if (r0 == 0) {
        char *v0 = p0->f_14;
        ((struct sub_2F31D8_v0 *)v0)->f_30 = sub_2F31D8_vec4_fffi(((((p0->f_78
            - p0->f_7c) / p0->f_78) * (*(const float *)q2 - *(const float
            *)q1)) + *(const float *)q1), ((((p0->f_78 - p0->f_7c) / p0->f_78)
            * (*(const float *)(q2 + 0x4) - *(const float *)(q1 + 0x4))) + *(
            const float *)(q1 + 0x4)), ((((p0->f_78 - p0->f_7c) / p0->f_78) * (
            *(const float *)(q2 + 0x8) - *(const float *)(q1 + 0x8))) + *(
            const float *)(q1 + 0x8)), *(const unsigned int *)(q1 + 0xC));
        return 0;
    } else {
        return 1;
    }
}
