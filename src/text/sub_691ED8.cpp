/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_691ED8`
 * Address  : 0x00691ED8
 * Extent   : 0x00691ED8 .. 0x00692130 (600 bytes, 150 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_63E170`, at 0x0063E170 (disc)
 * Callee   : `sub_63F528`, at 0x0063F528 (disc)
 * Callee   : `sub_641370`, at 0x00641370 (disc)
 * Callee   : `sub_641458`, at 0x00641458 (disc)
 * Callee   : `sub_641670`, at 0x00641670 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 600 bytes at
 *            0x00691ED8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_691ED8.cpp
 *     disc: match: 600 bytes at 0x691ED8
 *
 * What the code does
 * ------------------
 * It calls `sub_641458` and `sub_641670` and writes one field. It tests
 * `p1 != 0`: when it holds, it calls `sub_63F528` and writes one field;
 * otherwise it calls `sub_641370` and `sub_63E170`, writes one field and
 * tests again.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * The frame
 * ---------
 * The locals `l0`, `l1` and `l2` are in the frame of 240 bytes, above the
 * 112 bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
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
 * * The arguments of `sub_641370`.  The code hands it none, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r3`, `r4`, `r5`, `r6` is its own.
 * * The arguments of `sub_641458`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
 * * The returned structure.  `sub_63F528` returns `struct sub_691ED8_l2`:
 *   a structure comes back in memory, at an address the caller hands over
 *   as a hidden first argument, and the compiler gives it a slot after
 *   the locals, which the size of the disc's frame shows.  Only the
 *   fields the code reads are written; the structure's name and what else
 *   it holds are not known (docs/COMPILER.md, a structure returned in
 *   memory).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_691ED8_s0`, `struct sub_691ED8_s1`,
 *   `struct sub_691ED8_s2`, `struct sub_691ED8_s3`,
 *   `struct sub_691ED8_vec4` stand for what a pointer points to: only the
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
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_691ED8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_691ED8_l2 {
    unsigned int f_0;
};

struct sub_691ED8_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_691ED8_vec4 sub_691ED8_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_691ED8_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_691ED8_s0;
struct sub_691ED8_s1;
struct sub_691ED8_s2;
struct sub_691ED8_s3;
struct sub_691ED8_s0 {
    char pad_0[0x4];
    float f_4;
    float f_8;
};
struct sub_691ED8_s1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_691ED8_s2 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_691ED8_s3 {
    char pad_0[0x4];
    char *f_4;
    char pad_8[0x18];
    unsigned int f_20;
    unsigned int f_24;
    char pad_28[0x10];
    unsigned int f_38;
};

extern "C" {
extern unsigned char sub_63E170(struct sub_691ED8_vec4 *,
                                struct sub_691ED8_vec4 *,
                                void *);
extern struct sub_691ED8_l2 sub_63F528(struct sub_691ED8_vec4 *,
                                       struct sub_691ED8_vec4 *,
                                       void *);
extern unsigned int sub_641370(void);
extern void sub_641458(void *);
extern void sub_641670(void *, int, int, int);
}

extern "C" void sub_691ED8(struct sub_691ED8_s3 *p0, int p1)
{
    struct sub_691ED8_vec4 l0;
    struct sub_691ED8_vec4 l1;
    struct sub_691ED8_l2 l2;
    struct sub_691ED8_s2 *q0 = (struct sub_691ED8_s2 *)((char *)p0 + 0x10);
    char *v0 = p0->f_4;
    struct sub_691ED8_s0 *q1 = (struct sub_691ED8_s0 *)(v0 + 0x1C);
    struct sub_691ED8_s1 *q2 = (struct sub_691ED8_s1 *)(v0 + 0x40);
    char *q3 = (char *)p0 + 0x24;
    l0 =
        sub_691ED8_vec4(((q1->f_4 * q2->f_0) + q0->f_0),
                        ((q1->f_4 * q2->f_4) + q0->f_4),
                        ((q1->f_4 * q2->f_8) + q0->f_8),
                        ((q1->f_4 * q2->f_c) + q0->f_c));
    l1 =
        sub_691ED8_vec4((q0->f_0 - (q1->f_8 * q2->f_0)),
                        (q0->f_4 - (q1->f_8 * q2->f_4)),
                        (q0->f_8 - (q1->f_8 * q2->f_8)),
                        (q0->f_c - (q1->f_8 * q2->f_c)));
    sub_641458(q3);
    sub_641670(q3, 6, 0, 0);
    p0->f_38 = (unsigned int)(v0 + 0x2C);
    if (p1 != 0) {
        l2 = sub_63F528(&l0, &l1, q3);
        p0->f_20 = l2.f_0;
    } else {
        unsigned int r3 = sub_641370();
        p0->f_24 = r3;
        unsigned char r4 = sub_63E170(&l0, &l1, q3);
        if (r4 != 0) {
            p0->f_20 = -1;
        } else {
            sub_641458(q3);
            p0->f_20 = -1;
        }
    }
}
