/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with four tests: it calls `sub_24F648`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_335108`
 * Address  : 0x00335108
 * Extent   : 0x00335108 .. 0x00335208 (256 bytes, 64 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F648`, at 0x0024F648 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A0F54, 0x008A0F58, 0x008A0F5C (disc),
 *            the slots of the three TOC entries it reads
 * Global   : `g_101EFA60`, at 0x101EFA60 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 256 bytes at
 *            0x00335108 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_335108.cpp
 *     disc: match: 256 bytes at 0x335108, and its TOC entries at 0x8A0F54,
 *       0x8A0F58, 0x8A0F5C
 *
 * What the code does
 * ------------------
 * It tests `!(p1->f_34 < 0.8f)`: when it holds, it calls `sub_24F648` and
 * tests again; otherwise it returns `0`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.  `sub_24F648` is not a function of the game but a TOC-adjusting
 * stub the linker put between the functions: the call goes through it,
 * and the link step writes the TOC restore after the call, as the disc
 * has it (docs/ABI.md, the stub groups and the import stubs).  Its last 4
 * bytes are a `nop` the assembler writes, and the disc has it before the
 * next function: the compiler aligns on eight bytes a label only a branch
 * reaches (`.p2align 3`), the function's section takes that alignment,
 * and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, the first time with
 * `lfs f0,0x1038(r2)`; they follow each other, but the code first reads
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
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_335108_s0`, `struct sub_335108_s1`,
 *   `struct sub_335108_s2`, `struct sub_335108_s3`,
 *   `struct sub_335108_s4`, `struct sub_335108_vec4` stand for what a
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
 * * The tests in one value.  `c0` holds the tests as one `bool`, which
 *   the compiler lays out as the disc does; the same tests written in the
 *   `if` give other bytes (docs/COMPILER.md, a test and a call as one
 *   truth value).
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_335108` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_335108_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_335108_s0;
struct sub_335108_s1;
struct sub_335108_s2;
struct sub_335108_s3;
struct sub_335108_s4;
struct sub_335108_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_335108_s1 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_335108_s2 {
    char pad_0[0x78];
    unsigned char f_78;
};
struct sub_335108_s3 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_335108_s4 {
    char pad_0[0x10];
    struct sub_335108_vec4 f_10;
    char pad_20[0x14];
    float f_34;
    char pad_38[0x18];
    struct sub_335108_s2 *f_50;
};

extern "C" {
extern char g_101EFA60[];
extern char *sub_24F648(unsigned long long,
                        struct sub_335108_vec4,
                        unsigned int);
}

extern "C" int sub_335108(struct sub_335108_s3 *p0, struct sub_335108_s4 *p1)
{
    if (!(p1->f_34 < 0.8f)) {
        struct sub_335108_s2 *v0 = p1->f_50;
        bool c0 = v0 != 0 && (v0->f_78 & 0xF) != 0;
        if (c0) {
            return 0;
        }
        char *r0 =
            sub_24F648(((unsigned long long)(unsigned int)g_101EFA60 + 8),
                       p1->f_10,
                       p0->f_14);
        if (r0 != 0) {
            struct sub_335108_s0 *q0 = (struct sub_335108_s0 *)(r0 + 0x30);
            struct sub_335108_s1 *q1 =
                (struct sub_335108_s1 *)((char *)p1 + 0x10);
            if (!((((q0->f_8 - q1->f_8) * (q0->f_8 - q1->f_8))
                    + (((q0->f_0 - q1->f_0) * (q0->f_0 - q1->f_0))
                            + ((q0->f_4 - q1->f_4)
                                    * (q0->f_4 - q1->f_4)))) < 4.0f)) {
                return 1;
            } else {
                return 0;
            }
        } else {
            return 1;
        }
    } else {
        return 0;
    }
}
