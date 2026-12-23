/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls a function through a pointer.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006D04F8
 * Extent   : 0x006D04F8 .. 0x006D0610 (280 bytes, 70 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 280 bytes at
 *            0x006D04F8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6D04F8.c
 *     disc: match: 280 bytes at 0x6D04F8
 *
 * What the code does
 * ------------------
 * It tests `((char *)p0->f_8 + 0x8) > p0->f_4`: when it holds, it calls a
 * function through a pointer and tests again. It writes three fields.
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6D04F8_s0`, `struct sub_6D04F8_s1` stand for what a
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
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_6D04F8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6D04F8_s0;
struct sub_6D04F8_s1;
struct sub_6D04F8_s0 {
    unsigned int f_0;
    unsigned int f_4;
};
struct sub_6D04F8_s1 {
    char pad_0[0x4];
    unsigned int f_4;
    struct sub_6D04F8_s0 *f_8;
    char *f_c;
};

void sub_6D04F8(struct sub_6D04F8_s1 *p0,
                int p1,
                int p2,
                int p3,
                int p4,
                int p5,
                int p6,
                int p7)
{
    if (((char *)p0->f_8 + 0x8) > p0->f_4) {
        char *v0 = p0->f_c;
        int r0 = ((int (*)(char *, int))v0)(p0, 2);
        if (r0 != 0) {
            return;
        }
    }
    struct sub_6D04F8_s0 *v1 = p0->f_8;
    v1->f_0 = ((((p1 << 5) & 0x1FE0) + 0x1A08) | 0x40000);
    v1->f_4 =
        (((p7 << 0x14) & 0xFF00000)
                | ((((p5 << 0xC) & 0xFF000)
                        | (((p2 & 0xFF) | ((p3 << 8) & 0xFF00))
                                | ((p4 << 0x10) & 0xFF0000))) | (p6 << 0x1C)));
    p0->f_8 = ((char *)v1 + 0x8);
}
