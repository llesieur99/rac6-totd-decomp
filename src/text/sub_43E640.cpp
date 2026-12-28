/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_43E640`
 * Address  : 0x0043E640
 * Extent   : 0x0043E640 .. 0x0043E784 (324 bytes, 81 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_250918`, at 0x00250918 (disc)
 * Callee   : `sub_250D48`, at 0x00250D48 (disc)
 * Callee   : `sub_252DC8`, at 0x00252DC8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A5474, 0x008A5478, 0x008A547C (disc),
 *            the slots of the three TOC entries it reads
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 324 bytes at
 *            0x0043E640 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_43E640.cpp
 *     disc: match: 324 bytes at 0x43E640, and its TOC entries at 0x8A5474,
 *       0x8A5478, 0x8A547C
 *
 * What the code does
 * ------------------
 * It tests `p0->f_105 != 0`: when it holds, it calls `sub_250D48` and
 * `sub_252DC8` and `sub_250918` and writes three fields.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_250918` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_250D48` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_252DC8` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, the first time with
 * `lfs f11,0x555C(r2)`; they follow each other, but the code first reads
 * them in another order than the disc lays them.  The compiler writes a
 * file's entries in the order of their first use, so another function of
 * the game's file reads one of them first, or the compiler's order of
 * their first use is not the code's.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * each slot is the base plus a displacement of the code, the `Slots`
 * line.  The gate compiles the file to the compiler's assembly, gives
 * each entry (`.tc32`) a section of its own, and links each at the slot
 * of the `Slots` line that holds its value on the disc, one slot each;
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds a constant is the constant itself, so the literal
 * of the source is checked bit for bit.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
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
 *   `struct sub_43E640_s0`, `struct sub_43E640_s1`,
 *   `struct sub_43E640_s2`, `struct sub_43E640_s3`,
 *   `struct sub_43E640_v0`, `struct sub_43E640_vec4` stand for what a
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
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_43E640` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_43E640_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_43E640_vec4 sub_43E640_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_43E640_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_43E640_v0 {
    char pad_0[0x30];
    struct sub_43E640_vec4 f_30;
};

struct sub_43E640_s0;
struct sub_43E640_s1;
struct sub_43E640_s2;
struct sub_43E640_s3;
struct sub_43E640_s0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_43E640_s1 {
    char pad_0[0x30];
    struct sub_43E640_vec4 f_30;
};
struct sub_43E640_s2 {
    char pad_0[0x10];
    struct sub_43E640_vec4 f_10;
    char pad_20[0x10];
    struct sub_43E640_vec4 f_30;
};
struct sub_43E640_s3 {
    char pad_0[0x14];
    struct sub_43E640_s2 *f_14;
    char pad_18[0x88];
    struct sub_43E640_vec4 f_a0;
    char pad_b0[0x38];
    float f_e8;
    float f_ec;
    float f_f0;
    char pad_f4[0x11];
    unsigned char f_105;
};

extern "C" {
extern char g_10731DA0[];
extern float sub_250918(float);
extern float sub_250D48(void *, float, float);
extern float sub_252DC8(float);
}

extern "C" void sub_43E640(struct sub_43E640_s3 *p0)
{
    if (p0->f_105 != 0) {
        struct sub_43E640_s1 *v0 = (struct sub_43E640_s1 *)p0->f_14;
        float v1 = p0->f_e8;
        p0->f_a0 = v0->f_30;
        float r0 = sub_250D48(g_10731DA0, (p0->f_ec * 0.017453292f), 1.0f);
        float r1 = sub_252DC8((v1 + r0));
        float v2 = p0->f_f0;
        p0->f_e8 = r1;
        float r2 = sub_250918(r1);
        struct sub_43E640_s2 *v3 = p0->f_14;
        struct sub_43E640_vec4 s0 = v3->f_10;
        struct sub_43E640_s0 *q0 = (struct sub_43E640_s0 *)((char *)v3 + 0x30);
        v3->f_30 =
            sub_43E640_vec4((((v2 * r2) * s0.x) + q0->f_0),
                            (((v2 * r2) * s0.y) + q0->f_4),
                            (((v2 * r2) * s0.z) + q0->f_8),
                            (((v2 * r2) * s0.w) + q0->f_c));
    }
}
