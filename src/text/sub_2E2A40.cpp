/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_2E2A40`
 * Address  : 0x002E2A40
 * Extent   : 0x002E2A40 .. 0x002E2ADC (156 bytes, 39 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_250288`, at 0x00250288 (disc)
 * Callee   : `sub_2513F8`, at 0x002513F8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x0089F680 (disc), the TOC entry it reads
 * Function : `sub_2E2A38`, at 0x002E2A38 (disc), its descriptor at 0x0086CFD0
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 156 bytes at
 *            0x002E2A40 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x0089F680.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_2E2A40.cpp
 *     disc: match: 156 bytes at 0x2E2A40, and its TOC entries at 0x89F680
 *
 * What the code does
 * ------------------
 * It calls `sub_2513F8` and passes it its first argument. It writes a
 * value computed from the 64-bit field at 0x118 of the object pointed to
 * by the pointer at 0x14 of its first argument and the 32-bit field at
 * 0x68 of the object pointed to by the pointer at 0x54 of the object
 * pointed to by the pointer at 0x14 of its first argument into the 64-bit
 * field at 0x118 of the object pointed to by the pointer at 0x14 of its
 * first argument. It then calls `sub_250288` and passes it three
 * arguments: the 32-bit field at 0x14 of its first argument; 0; and the
 * pointer at 0x68 of the object pointed to by the pointer at 0x54 of the
 * object pointed to by the pointer at 0x14 of its first argument,
 * advanced by 0x-1. It writes the address of the function `sub_2E2A38`
 * into the 32-bit field at 0x4 of the member 0x20 bytes into its first
 * argument; it writes its first argument into the 32-bit field at 0x8 of
 * the member 0x20 bytes into its first argument.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  `sub_250288` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_2513F8` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).
 *
 * The TOC ------- The function reads one entry of the TOC, the first time
 * with `lwz r3,-0x8A0(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a function holds
 * its descriptor's - the function's name - and the link places the name
 * at the descriptor the disc has for it, the `Function` line; the gate
 * checks that this descriptor's first word is the function's code and its
 * second a TOC base.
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
 * * The arguments of `sub_250288`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7`, `r8`, `r9`, `r10` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_2E2A40_s0`, `struct sub_2E2A40_s1`,
 *   `struct sub_2E2A40_s2`, `struct sub_2E2A40_s3`,
 *   `struct sub_2E2A40_s4`, `struct sub_2E2A40_s5` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_2E2A40` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_2E2A40_s0;
struct sub_2E2A40_s1;
struct sub_2E2A40_s2;
struct sub_2E2A40_s3;
struct sub_2E2A40_s4;
struct sub_2E2A40_s5;
struct sub_2E2A40_s0 {
    char pad_0[0x4];
    unsigned int f_4;
    unsigned int f_8;
};
struct sub_2E2A40_s1 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_2E2A40_s2 {
    char pad_0[0x68];
    char *f_68;
};
struct sub_2E2A40_s3 {
    char pad_0[0x54];
    struct sub_2E2A40_s1 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_2E2A40_s4 {
    char pad_0[0x54];
    struct sub_2E2A40_s2 *f_54;
};
struct sub_2E2A40_s5 {
    char pad_0[0x14];
    struct sub_2E2A40_s4 *f_14;
};

extern "C" {
extern void sub_2E2A38(void);
extern void sub_250288(void *, int, void *);
extern void sub_2513F8(void *);
}

extern "C" void sub_2E2A40(struct sub_2E2A40_s5 *p0)
{
    sub_2513F8(p0);
    struct sub_2E2A40_s3 *v0 = (struct sub_2E2A40_s3 *)p0->f_14;
    struct sub_2E2A40_s1 *v1 = v0->f_54;
    v0->f_118 =
        (v0->f_118
                & (~((unsigned long long)(((unsigned long long)1 << v1->f_68)
                        - 1) << 1)));
    struct sub_2E2A40_s4 *v2 = p0->f_14;
    struct sub_2E2A40_s2 *v3 = v2->f_54;
    char *v4 = v3->f_68;
    char *q0 = v4 - 0x1;
    sub_250288(v2, 0, q0);
    struct sub_2E2A40_s0 *q1 = (struct sub_2E2A40_s0 *)((char *)p0 + 0x20);
    q1->f_4 = (unsigned int)sub_2E2A38;
    q1->f_8 = (unsigned int)p0;
}
