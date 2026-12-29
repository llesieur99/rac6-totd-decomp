/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with five tests: it calls `sub_494348` and `sub_24ECB8`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_39FD40`
 * Address  : 0x0039FD40
 * Extent   : 0x0039FD40 .. 0x0039FF38 (504 bytes, 126 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24ECB8`, at 0x0024ECB8 (disc)
 * Callee   : `sub_494348`, at 0x00494348 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A2E10, 0x008A2E14, 0x008A2E18, 0x008A2E1C,
 *            0x008A2E20, 0x008A2E2C, 0x008A2E30, 0x008A2E34,
 *            0x008A2E38, 0x008A2E3C (disc),
 *            the slots of the ten TOC entries it reads
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 504 bytes at
 *            0x0039FD40 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_39FD40.cpp
 *     disc: match: 504 bytes at 0x39FD40, and its TOC entries at 0x8A2E10,
 *       0x8A2E14, 0x8A2E18, 0x8A2E1C, 0x8A2E20, 0x8A2E2C, 0x8A2E30, 0x8A2E34,
 *       0x8A2E38, 0x8A2E3C
 *
 * What the code does
 * ------------------
 * It writes one field. It tests `v0 != 0`: when it holds, it writes one
 * field and tests again; otherwise it calls `sub_24ECB8` and tests again.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24ECB8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * Its last 4 bytes are a `nop` the assembler writes, and the disc has it
 * before the next function: the compiler aligns on eight bytes a label
 * only a branch reaches (`.p2align 3`), the function's section takes that
 * alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads ten entries of the TOC, the first time with
 * `lwz r31,0x2EF4(r2)`; they do not follow each other.  The compiler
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
 *   `struct sub_39FD40_s0`, `struct sub_39FD40_s1`,
 *   `struct sub_39FD40_s2`, `struct sub_39FD40_s3`,
 *   `struct sub_39FD40_s4`, `struct sub_39FD40_s5`,
 *   `struct sub_39FD40_s6`, `struct sub_39FD40_s7`,
 *   `struct sub_39FD40_s8`, `struct sub_39FD40_s9` stand for what a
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
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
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
 * * The name.  `sub_39FD40` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_39FD40_s0;
struct sub_39FD40_s1;
struct sub_39FD40_s2;
struct sub_39FD40_s3;
struct sub_39FD40_s4;
struct sub_39FD40_s5;
struct sub_39FD40_s6;
struct sub_39FD40_s7;
struct sub_39FD40_s8;
struct sub_39FD40_s9;
struct sub_39FD40_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_39FD40_s1 {
    unsigned int f_0;
};
struct sub_39FD40_s2 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_39FD40_s3 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_39FD40_s4 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_39FD40_s5 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_39FD40_s6 {
    char pad_0[0x54];
    struct sub_39FD40_s3 *f_54;
};
struct sub_39FD40_s7 {
    char pad_0[0x54];
    struct sub_39FD40_s4 *f_54;
};
struct sub_39FD40_s8 {
    char pad_0[0x54];
    struct sub_39FD40_s5 *f_54;
};
struct sub_39FD40_s9 {
    char pad_0[0x14];
    struct sub_39FD40_s7 *f_14;
    char pad_18[0x18];
    float f_30;
    unsigned char f_34;
};

extern "C" {
extern struct sub_39FD40_s1 g_106755B0[];
extern struct sub_39FD40_s2 g_10731D00[];
extern char g_10731DA0[];
extern unsigned char sub_24ECB8(void *, void *, float);
extern void sub_494348(void *, void *, float, float, float);
}

extern "C" void sub_39FD40(struct sub_39FD40_s9 *p0)
{
    struct sub_39FD40_s0 *q0 = (struct sub_39FD40_s0 *)((char *)p0 + 0x20);
    unsigned char v0 = q0->f_8;
    q0->f_8 = 0;
    if (v0 != 0) {
        unsigned int v1 = g_106755B0->f_0;
        g_106755B0->f_0 = ((((v1 * 0x343FD) + 0x270000) - 0x613D) >> 1);
        if ((((float)((((v1 * 0x343FD) + 0x270000) - 0x613D) >> 8)
                * 5.9604645e-08f) + 0.0f) < 0.33f) {
            struct sub_39FD40_s7 *v2 = p0->f_14;
            struct sub_39FD40_s4 *v3 = v2->f_54;
            char *v4 = v3->f_40;
            char *q1 = v4 + 0x40;
            sub_494348(v2, q1, 0.0f, 1.0f, 0.05f);
        } else {
            if ((((float)((((v1 * 0x343FD) + 0x270000) - 0x613D) >> 8)
                    * 5.9604645e-08f) + 0.0f) < 0.66f) {
                struct sub_39FD40_s6 *v5 = (struct sub_39FD40_s6 *)p0->f_14;
                struct sub_39FD40_s3 *v6 = v5->f_54;
                char *v7 = v6->f_40;
                char *q2 = v7 + 0x60;
                sub_494348(v5, q2, 0.0f, 1.0f, 0.05f);
            } else {
                struct sub_39FD40_s8 *v8 = (struct sub_39FD40_s8 *)p0->f_14;
                struct sub_39FD40_s5 *v9 = v8->f_54;
                char *v10 = v9->f_40;
                char *q3 = v10 + 0x80;
                sub_494348(v8, q3, 0.0f, 1.0f, 0.05f);
            }
        }
        unsigned char v11 = p0->f_34;
        if (v11 == 0) {
            unsigned int v12 = g_106755B0->f_0;
            g_106755B0->f_0 = ((((v12 * 0x343FD) + 0x270000) - 0x613D) >> 1);
            p0->f_30 =
                ((((float)((((v12 * 0x343FD) + 0x270000) - 0x613D) >> 8)
                        * 5.9604645e-08f)
                                + ((float)((((v12 * 0x343FD) + 0x270000)
                                        - 0x613D) >> 8) * 5.9604645e-08f))
                                                + 2.0f);
        }
    } else {
        char *q4 = (char *)p0 + 0x30;
        unsigned char r3 = sub_24ECB8(g_10731DA0, q4, 1.0f);
        if (r3 != 0) {
            q0->f_0 = v0;
            q0->f_8 = 1;
            float v13 = g_10731D00->f_b4;
            q0->f_4 = v13;
            p0->f_34 = v0;
        }
    }
}
