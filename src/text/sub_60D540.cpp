/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a switch: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_60D540`
 * Address  : 0x0060D540
 * Extent   : 0x0060D540 .. 0x0060D678 (312 bytes, 78 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_59DF20`, at 0x0059DF20 (disc)
 * Callee   : `sub_59E490`, at 0x0059E490 (disc)
 * Callee   : `sub_59E6E0`, at 0x0059E6E0 (disc)
 * Callee   : `sub_59E760`, at 0x0059E760 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 312 bytes at
 *            0x0060D540 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_60D540.cpp
 *     disc: match: 312 bytes at 0x60D540
 *
 * What the code does
 * ------------------
 * It switches on `p0->f_0`: four values have a case each.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_59DF20` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_59E490` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_59E6E0` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).  `sub_59E760` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  Its last 4 bytes are a `nop` the
 * assembler writes, and the disc has it before the next function: the
 * compiler aligns on eight bytes a label only a branch reaches
 * (`.p2align 3`), the function's section takes that alignment, and its
 * size is rounded to it.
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_60D540_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_60D540` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_60D540_s0;
struct sub_60D540_s0 {
    unsigned char f_0;
    char pad_1[0x1B];
    float f_1c;
};

extern "C" {
extern void sub_59DF20(void *, void *, void *, void *, void *, void *, void *);
extern void sub_59E490(void *, void *, void *, void *, void *);
extern void sub_59E6E0(void *, void *, float, void *, void *, void *);
extern void sub_59E760(void *, float, void *, void *, void *);
}

extern "C" void sub_60D540(struct sub_60D540_s0 *p0, int p1, int p2, int p3)
{
    switch (p0->f_0) {
    case 1: {
        char *q0 = (char *)p0 + 0x20;
        char *q1 = (char *)p0 + 0x10;
        sub_59E490(q1, q0, (void *)p1, (void *)p2, (void *)p3);
        break;
    }
    case 5: {
        char *q2 = (char *)p0 + 0x10;
        sub_59E760(q2, p0->f_1c, (void *)p1, (void *)p2, (void *)p3);
        break;
    }
    case 6: {
        char *q3 = (char *)p0 + 0x10;
        char *q4 = (char *)p0 + 0x20;
        sub_59E6E0(q3, q4, p0->f_1c, (void *)p1, (void *)p2, (void *)p3);
        break;
    }
    case 4: {
        char *q5 = (char *)p0 + 0x40;
        char *q6 = (char *)p0 + 0x10;
        char *q7 = (char *)p0 + 0x20;
        char *q8 = (char *)p0 + 0x30;
        sub_59DF20(q5, q6, q7, q8, (void *)p1, (void *)p2, (void *)p3);
        break;
    }
    }
}
