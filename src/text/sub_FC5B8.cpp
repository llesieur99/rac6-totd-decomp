/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls a function through a pointer.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_FC5B8`
 * Address  : 0x000FC5B8
 * Extent   : 0x000FC5B8 .. 0x000FC680 (200 bytes, 50 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 200 bytes at
 *            0x000FC5B8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_FC5B8.cpp
 *     disc: match: 200 bytes at 0xFC5B8
 *
 * What the code does
 * ------------------
 * It calls a function through a pointer and moves its variable on. It
 * tests `q0->f_8 == 0x2F7`: when it holds, it tests again and moves its
 * variable on. It writes one field.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  A call through a pointer owes
 * nothing to the link step: the pointer is the address of the function's
 * descriptor, `bctrl` jumps to the address in its first word with its
 * second in `r2`, the callee's TOC, and the caller's TOC waits in its
 * save slot at `0x28(r1)`, where the compiler stores it before the call
 * and loads it back after (docs/ABI.md).  Its last 4 bytes are a `nop`
 * the assembler writes, and the disc has it before the next function: the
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
 *   `struct sub_FC5B8_s0`, `struct sub_FC5B8_s1`, `struct sub_FC5B8_s2`,
 *   `struct sub_FC5B8_s3`, `struct sub_FC5B8_s4`, `struct sub_FC5B8_s5`
 *   stand for what a pointer points to: only the fields the code reaches
 *   are written, at their offsets, named by them, with padding between
 *   them; the rest of the layout is unknown.  The code reaches the fields
 *   through the structure because the compiler then keeps each field's
 *   offset in the load or store that uses it, as the disc does; a byte
 *   pointer plus an offset makes it compute the address apart when the
 *   code reaches the same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_FC5B8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_FC5B8_s0;
struct sub_FC5B8_s1;
struct sub_FC5B8_s2;
struct sub_FC5B8_s3;
struct sub_FC5B8_s4;
struct sub_FC5B8_s5;
struct sub_FC5B8_s0 {
    struct sub_FC5B8_s4 *f_0;
    char pad_4[0x4];
    unsigned int f_8;
};
struct sub_FC5B8_s1 {
    char pad_0[0x84];
    char *f_84;
};
struct sub_FC5B8_s2 {
    char pad_0[0x24];
    char *f_24;
};
struct sub_FC5B8_s3 {
    struct sub_FC5B8_s1 *f_0;
};
struct sub_FC5B8_s4 {
    char pad_0[0x1C];
    unsigned int f_1c;
};
struct sub_FC5B8_s5 {
    struct sub_FC5B8_s2 *f_0;
    char pad_4[0xC];
    struct sub_FC5B8_s3 *f_10;
    char pad_14[0x4];
    unsigned int f_18;
};

extern "C" void sub_FC5B8(struct sub_FC5B8_s5 *p0)
{
    unsigned int x0;
    ((void (*)(void *))(p0->f_0)->f_24)(p0);
    ((void (*)(void *))((p0->f_10)->f_0)->f_84)(p0->f_10);
    struct sub_FC5B8_s0 *q0 = (struct sub_FC5B8_s0 *)((char *)p0->f_10 + 0x68);
    x0 = 1;
    if (q0->f_8 == 0x2F7) {
        x0 = 1;
        if (q0->f_0 != 0) {
            x0 = (q0->f_0)->f_1c;
        }
    }
    p0->f_18 = x0;
}
