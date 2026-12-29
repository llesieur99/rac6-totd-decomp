/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with five tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1C620`
 * Address  : 0x0001C620
 * Extent   : 0x0001C620 .. 0x0001C728 (264 bytes, 66 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_1A2A0`, at 0x0001A2A0 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x0088825C, 0x00888260, 0x00888264 (disc),
 *            the slots of the three TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 264 bytes at
 *            0x0001C620 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1C620.cpp
 *     disc: match: 264 bytes at 0x1C620, and its TOC entries at 0x88825C,
 *       0x888260, 0x888264
 *
 * What the code does
 * ------------------
 * It calls `sub_10DC0`. It tests `((p0->f_10)->f_5c4)->f_1c70 != 0x6E`:
 * when it holds, it tests again; otherwise it tests again. It calls
 * `sub_1A2A0`.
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
 * The TOC
 * -------
 * The function reads three entries of the TOC, the first time with
 * `lfs f1,-0x7CD4(r2)`; they follow each other, but the code first reads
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
 * entries are compared too: an entry that holds a constant is the
 * constant itself, so the literal of the source is checked bit for bit.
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
 * * The arguments of `sub_11330`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_1C620_s0`, `struct sub_1C620_s1`, `struct sub_1C620_s2`,
 *   `struct sub_1C620_s3`, `struct sub_1C620_s4` stand for what a pointer
 *   points to: only the fields the code reaches are written, at their
 *   offsets, named by them, with padding between them; the rest of the
 *   layout is unknown.  The code reaches the fields through the structure
 *   because the compiler then keeps each field's offset in the load or
 *   store that uses it, as the disc does; a byte pointer plus an offset
 *   makes it compute the address apart when the code reaches the same
 *   field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_1C620` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1C620_s0;
struct sub_1C620_s1;
struct sub_1C620_s2;
struct sub_1C620_s3;
struct sub_1C620_s4;
struct sub_1C620_s0 {
    char pad_0[0x1C70];
    unsigned int f_1c70;
};
struct sub_1C620_s1 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_1C620_s2 {
    char pad_0[0x5C4];
    struct sub_1C620_s0 *f_5c4;
    char pad_5c8[0x29C];
    unsigned char f_864;
};
struct sub_1C620_s3 {
    char pad_0[0x54];
    struct sub_1C620_s1 *f_54;
};
struct sub_1C620_s4 {
    char pad_0[0x4];
    struct sub_1C620_s3 *f_4;
    char pad_8[0x8];
    struct sub_1C620_s2 *f_10;
};

extern "C" {
extern int sub_10DC0(void *);
extern void sub_11230(void *, void *, float, float, float);
extern unsigned char sub_11330(void *);
extern void sub_1A2A0(void *);
extern void sub_BEE48(void *, int, int);
}

extern "C" void sub_1C620(struct sub_1C620_s4 *p0)
{
    int r0 = sub_10DC0(p0->f_4);
    if (((p0->f_10)->f_5c4)->f_1c70 != 0x6E) {
        if (r0 != 5) {
            char *q0 = ((p0->f_4)->f_54)->f_40 + 0xA0;
            sub_11230(p0->f_4, q0, 0.0f, 1.0f, 0.05f);
        } else {
            unsigned char r3 = sub_11330(p0->f_4);
            if (r3 != 0) {
                sub_BEE48(p0->f_10, 0x499, 1);
                (p0->f_10)->f_864 = 0;
            }
        }
    } else {
        if (r0 == 3) {
            unsigned char r5 = sub_11330(p0->f_4);
            if (r5 != 0) {
                sub_BEE48(p0->f_10, 0x498, 1);
            }
        }
    }
    sub_1A2A0(p0);
}
