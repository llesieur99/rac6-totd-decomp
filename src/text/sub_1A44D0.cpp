/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a switch: it calls `sub_11230`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1A44D0`
 * Address  : 0x001A44D0
 * Extent   : 0x001A44D0 .. 0x001A4648 (376 bytes, 94 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00894040, 0x00894058, 0x0089406C, 0x0089410C (disc),
 *            the slots of the four TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 376 bytes at
 *            0x001A44D0 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1A44D0.cpp
 *     disc: match: 376 bytes at 0x1A44D0, and its TOC entries at 0x894040,
 *       0x894058, 0x89406C, 0x89410C
 *
 * What the code does
 * ------------------
 * It switches on `p0->f_8ec`: six values have a case each.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lwz r11,0x41D4(r2)`; they do not follow each other.  The compiler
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
 * entry that holds the address of a jump table is relocated to the table,
 * which the compiler writes in the code after the jump that reads it, so
 * its words are among the bytes compared; an entry that holds a constant
 * is the constant itself, so the literal of the source is checked bit for
 * bit.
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
 *   `struct sub_1A44D0_s0`, `struct sub_1A44D0_s1`,
 *   `struct sub_1A44D0_s10`, `struct sub_1A44D0_s11`,
 *   `struct sub_1A44D0_s12`, `struct sub_1A44D0_s2`,
 *   `struct sub_1A44D0_s3`, `struct sub_1A44D0_s4`,
 *   `struct sub_1A44D0_s5`, `struct sub_1A44D0_s6`,
 *   `struct sub_1A44D0_s7`, `struct sub_1A44D0_s8`,
 *   `struct sub_1A44D0_s9` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The `switch`.  The values each case holds are the code's.  The order
 *   of the cases is one that gives the disc's layout of the blocks; the
 *   values are plain numbers here, and the names the authors had for them
 *   are not known.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_1A44D0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1A44D0_s0;
struct sub_1A44D0_s1;
struct sub_1A44D0_s10;
struct sub_1A44D0_s11;
struct sub_1A44D0_s12;
struct sub_1A44D0_s2;
struct sub_1A44D0_s3;
struct sub_1A44D0_s4;
struct sub_1A44D0_s5;
struct sub_1A44D0_s6;
struct sub_1A44D0_s7;
struct sub_1A44D0_s8;
struct sub_1A44D0_s9;
struct sub_1A44D0_s0 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_1A44D0_s1 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_1A44D0_s10 {
    char pad_0[0x54];
    struct sub_1A44D0_s4 *f_54;
};
struct sub_1A44D0_s11 {
    char pad_0[0x54];
    struct sub_1A44D0_s5 *f_54;
};
struct sub_1A44D0_s12 {
    char pad_0[0x14];
    struct sub_1A44D0_s7 *f_14;
    char pad_18[0x8D4];
    unsigned int f_8ec;
};
struct sub_1A44D0_s2 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_1A44D0_s3 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_1A44D0_s4 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_1A44D0_s5 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_1A44D0_s6 {
    char pad_0[0x54];
    struct sub_1A44D0_s0 *f_54;
};
struct sub_1A44D0_s7 {
    char pad_0[0x54];
    struct sub_1A44D0_s1 *f_54;
};
struct sub_1A44D0_s8 {
    char pad_0[0x54];
    struct sub_1A44D0_s2 *f_54;
};
struct sub_1A44D0_s9 {
    char pad_0[0x54];
    struct sub_1A44D0_s3 *f_54;
};

extern "C" {
extern void sub_11230(void *, void *, float, float, float);
}

extern "C" void sub_1A44D0(struct sub_1A44D0_s12 *p0)
{
    switch (p0->f_8ec) {
    case 0: {
        struct sub_1A44D0_s7 *v0 = p0->f_14;
        struct sub_1A44D0_s1 *v1 = v0->f_54;
        char *v2 = v1->f_40;
        char *q0 = v2 + 0x2A0;
        sub_11230(v0, q0, 0.0f, 1.0f, 0.5f);
        break;
    }
    case 1: {
        struct sub_1A44D0_s11 *v3 = (struct sub_1A44D0_s11 *)p0->f_14;
        struct sub_1A44D0_s5 *v4 = v3->f_54;
        char *v5 = v4->f_40;
        char *q1 = v5 + 0xE0;
        sub_11230(v3, q1, 0.0f, 1.0f, 0.5f);
        break;
    }
    case 2: {
        struct sub_1A44D0_s10 *v6 = (struct sub_1A44D0_s10 *)p0->f_14;
        struct sub_1A44D0_s4 *v7 = v6->f_54;
        char *v8 = v7->f_40;
        char *q2 = v8 + 0x100;
        sub_11230(v6, q2, 0.0f, 1.0f, 0.5f);
        break;
    }
    case 3: {
        struct sub_1A44D0_s9 *v9 = (struct sub_1A44D0_s9 *)p0->f_14;
        struct sub_1A44D0_s3 *v10 = v9->f_54;
        char *v11 = v10->f_40;
        char *q3 = v11 + 0x160;
        sub_11230(v9, q3, 0.0f, 1.0f, 0.5f);
        break;
    }
    case 4: {
        struct sub_1A44D0_s8 *v12 = (struct sub_1A44D0_s8 *)p0->f_14;
        struct sub_1A44D0_s2 *v13 = v12->f_54;
        char *v14 = v13->f_40;
        char *q4 = v14 + 0x240;
        sub_11230(v12, q4, 0.0f, 1.0f, 0.5f);
        break;
    }
    case 5: {
        struct sub_1A44D0_s6 *v15 = (struct sub_1A44D0_s6 *)p0->f_14;
        struct sub_1A44D0_s0 *v16 = v15->f_54;
        char *v17 = v16->f_40;
        char *q5 = v17 + 0x340;
        sub_11230(v15, q5, 0.0f, 1.0f, 0.5f);
        break;
    }
    }
}
