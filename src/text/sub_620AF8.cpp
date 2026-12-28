/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_620AF8`
 * Address  : 0x00620AF8
 * Extent   : 0x00620AF8 .. 0x00620C4C (340 bytes, 85 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_59E560`, at 0x0059E560 (disc)
 * Callee   : `sub_59E780`, at 0x0059E780 (disc)
 * Callee   : `sub_5A6400`, at 0x005A6400 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 340 bytes at
 *            0x00620AF8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_620AF8.cpp
 *     disc: match: 340 bytes at 0x620AF8
 *
 * What the code does
 * ------------------
 * It calls `sub_59E780` and writes three fields. It tests `r0 != 0`: when
 * it holds, it writes one field. It calls `sub_5A6400` and writes five
 * fields. It tests `v0->f_94 != 0`: when it holds, it calls `sub_59E560`.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_59E560` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_59E780` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The arguments of `sub_59E560`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8` is its own.
 * * The arguments of `sub_59E780`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7`, `r8`, `r9`, `r10` is its own.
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
 * * The record.  `struct sub_620AF8_ivec4` is 16 bytes aligned on 16 that
 *   the code copies whole: the compiler moves such a record in two
 *   registers that follow each other, two `ld` and then two `std`, as the
 *   disc does, where two doublewords copied apart take any two registers
 *   (docs/COMPILER.md, a record copied whole).  Its fields are not known:
 *   four `unsigned int` are written, and fields of four bytes or fewer
 *   give the same bytes.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_620AF8_s0`, `struct sub_620AF8_s1`,
 *   `struct sub_620AF8_s2`, `struct sub_620AF8_s3`,
 *   `struct sub_620AF8_s4`, `struct sub_620AF8_s5`,
 *   `struct sub_620AF8_s6`, `struct sub_620AF8_s7`,
 *   `struct sub_620AF8_s8`, `struct sub_620AF8_vec4` stand for what a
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_620AF8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_620AF8_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_620AF8_ivec4 {
    unsigned int x;
    unsigned int y;
    unsigned int z;
    unsigned int w;
} __attribute__((aligned(16)));

struct sub_620AF8_s0;
struct sub_620AF8_s1;
struct sub_620AF8_s2;
struct sub_620AF8_s3;
struct sub_620AF8_s4;
struct sub_620AF8_s5;
struct sub_620AF8_s6;
struct sub_620AF8_s7;
struct sub_620AF8_s8;
struct sub_620AF8_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_620AF8_s1 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_620AF8_s2 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_620AF8_s3 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_620AF8_s4 {
    char pad_0[0x48];
    unsigned long long f_48;
};
struct sub_620AF8_s5 {
    char pad_0[0x94];
    unsigned int f_94;
};
struct sub_620AF8_s6 {
    char pad_0[0x1D0];
    struct sub_620AF8_ivec4 f_1d0;
    struct sub_620AF8_vec4 f_1e0;
    char pad_1f0[0x10];
    unsigned long long f_200;
    char pad_208[0x4];
    float f_20c;
    float f_210;
    char pad_214[0x4];
    unsigned int f_218;
    unsigned char f_21c;
    unsigned char f_21d;
    unsigned char f_21e;
    char pad_21f[0x161];
    struct sub_620AF8_s5 *f_380;
};
struct sub_620AF8_s7 {
    char pad_0[0x30];
    struct sub_620AF8_vec4 f_30;
    char pad_40[0x10];
    unsigned int f_50;
    char pad_54[0xA];
    unsigned char f_5e;
    char pad_5f[0x1];
    unsigned int f_60;
};
struct sub_620AF8_s8 {
    struct sub_620AF8_ivec4 f_0;
};

extern "C" {
extern void sub_59E560(void *, unsigned int);
extern char *sub_59E780(unsigned int);
extern float sub_5A6400(float);
}

extern "C" void sub_620AF8(struct sub_620AF8_s6 *p0,
                           struct sub_620AF8_s7 *p1,
                           struct sub_620AF8_s8 *p2,
                           unsigned char p3)
{
    struct sub_620AF8_s0 *q0 = (struct sub_620AF8_s0 *)((char *)p0 + 0x140);
    struct sub_620AF8_s1 *q1 = (struct sub_620AF8_s1 *)((char *)p0 + 0x1D0);
    p0->f_1d0 = p2->f_0;
    p0->f_1e0 = p1->f_30;
    struct sub_620AF8_s3 *q2 = (struct sub_620AF8_s3 *)((char *)p0 + 0x320);
    p0->f_20c =
        (((q0->f_8 - q1->f_8) * q2->f_8)
                + (((q0->f_0 - q1->f_0) * q2->f_0)
                        + ((q0->f_4 - q1->f_4) * q2->f_4)));
    struct sub_620AF8_s4 *r0 = (struct sub_620AF8_s4 *)sub_59E780(p1->f_50);
    struct sub_620AF8_s2 *q3 = (struct sub_620AF8_s2 *)((char *)p0 + 0x1E0);
    if (r0 != 0) {
        p0->f_200 = r0->f_48;
    }
    p0->f_218 = p1->f_60;
    p0->f_21c = p1->f_5e;
    float r1 =
        sub_5A6400(((q3->f_8 * q2->f_8)
                + ((q3->f_0 * q2->f_0) + (q3->f_4 * q2->f_4))));
    struct sub_620AF8_s5 *v0 = p0->f_380;
    p0->f_210 = r1;
    p0->f_21d = p3;
    p0->f_21e = 1;
    if (v0->f_94 != 0) {
        sub_59E560((void *)v0->f_94, p0->f_218);
    }
}
