/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 19 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_26BD38`
 * Address  : 0x0026BD38
 * Extent   : 0x0026BD38 .. 0x0026BED8 (416 bytes, 104 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F2E8`, at 0x0024F2E8 (disc)
 * Callee   : `sub_24FA08`, at 0x0024FA08 (disc)
 * Callee   : `sub_252D88`, at 0x00252D88 (disc)
 * Callee   : `sub_273D70`, at 0x00273D70 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00898A78 (disc), the first of the four TOC entries it reads
 * Global   : `g_0084C580`, at 0x0084C580 (disc)
 * Global   : `g_0084CA40`, at 0x0084CA40 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 416 bytes at
 *            0x0026BD38 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x00898A78.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_26BD38.cpp
 *     disc: match: 416 bytes at 0x26BD38, and its TOC entries at 0x898A78
 *
 * What the code does
 * ------------------
 * It calls `sub_252D88` and passes it its first argument. It writes the
 * address of the global `g_0084CA40` into the 32-bit field at 0x0 of the
 * object its first argument points to. It then calls `sub_24FA08` and
 * passes it the address 0x74 bytes into its first argument. It then calls
 * `sub_24FA08` and passes it the address 0x120 bytes into its first
 * argument. It then calls `sub_24FA08` and passes it the address 0x1CC
 * bytes into its first argument. It then calls `sub_273D70` and passes it
 * the address 0x278 bytes into its first argument. It then calls
 * `sub_24F2E8` and passes it the address 0x398 bytes into its first
 * argument. It then calls `sub_24F2E8` and passes it the address 0x43C
 * bytes into its first argument. It then calls `sub_24FA08` and passes it
 * the address 0x4E0 bytes into its first argument. It then calls
 * `sub_24FA08` and passes it the address 0x58C bytes into its first
 * argument. It then calls `sub_24FA08` and passes it the address 0x638
 * bytes into its first argument. It then calls `sub_252D88` and passes it
 * the address 0x6F0 bytes into its first argument. It writes the address
 * of the global `g_0084C580` into the 32-bit field at 0x0 of the member
 * 0x6F0 bytes into its first argument. It then calls `sub_24FA08` and
 * passes it the address 0x75C bytes into its first argument. It then
 * calls `sub_24FA08` and passes it the address 0x808 bytes into its first
 * argument. It then calls `sub_24FA08` and passes it the address 0x8B4
 * bytes into its first argument. It then calls `sub_24FA08` and passes it
 * the address 0x960 bytes into its first argument. It then calls
 * `sub_24FA08` and passes it the address 0xA0C bytes into its first
 * argument. It then calls `sub_24FA08` and passes it the address 0xAB8
 * bytes into its first argument. It then calls `sub_24FA08` and passes it
 * the address 0xB64 bytes into its first argument. It then calls
 * `sub_24FA08` and passes it the address 0xC10 bytes into its first
 * argument. It writes five fields, at offsets from 0x0 to 0xCDC of two
 * objects.
 *
 * The extent
 * ----------
 * A frame and 19 calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  `sub_24F2E8` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_24FA08` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).  `sub_252D88` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r29,-0x74A8(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes four four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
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
 * * The arguments of `sub_24FA08`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_26BD38_s0`, `struct sub_26BD38_s1`,
 *   `struct sub_26BD38_s2`, `struct sub_26BD38_s3` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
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
 * * The name.  `sub_26BD38` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_26BD38_s0;
struct sub_26BD38_s1;
struct sub_26BD38_s2;
struct sub_26BD38_s3;
struct sub_26BD38_s0 {
    unsigned int f_0;
};
struct sub_26BD38_s1 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_26BD38_s2 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_26BD38_s3 {
    unsigned int f_0;
    char pad_4[0xCD0];
    unsigned int f_cd4;
    char pad_cd8[0x4];
    float f_cdc;
};

extern "C" {
extern char g_0084C580[];
extern char g_0084CA40[];
extern struct sub_26BD38_s2 g_10731D00[];
extern void sub_24F2E8(void *);
extern void sub_24FA08(void *);
extern void sub_252D88(void *);
extern void sub_273D70(void *);
}

extern "C" void sub_26BD38(struct sub_26BD38_s3 *p0)
{
    sub_252D88(p0);
    p0->f_0 = (unsigned int)g_0084CA40;
    char *q0 = (char *)p0 + 0x74;
    sub_24FA08(q0);
    char *q1 = (char *)p0 + 0x120;
    sub_24FA08(q1);
    char *q2 = (char *)p0 + 0x1CC;
    sub_24FA08(q2);
    char *q3 = (char *)p0 + 0x278;
    sub_273D70(q3);
    char *q4 = (char *)p0 + 0x398;
    sub_24F2E8(q4);
    char *q5 = (char *)p0 + 0x43C;
    sub_24F2E8(q5);
    char *q6 = (char *)p0 + 0x4E0;
    sub_24FA08(q6);
    char *q7 = (char *)p0 + 0x58C;
    sub_24FA08(q7);
    char *q8 = (char *)p0 + 0x638;
    sub_24FA08(q8);
    struct sub_26BD38_s0 *q9 = (struct sub_26BD38_s0 *)((char *)p0 + 0x6F0);
    sub_252D88(q9);
    char *q10 = (char *)p0 + 0x75C;
    q9->f_0 = (unsigned int)g_0084C580;
    sub_24FA08(q10);
    char *q11 = (char *)p0 + 0x808;
    sub_24FA08(q11);
    char *q12 = (char *)p0 + 0x8B4;
    sub_24FA08(q12);
    char *q13 = (char *)p0 + 0x960;
    sub_24FA08(q13);
    char *q14 = (char *)p0 + 0xA0C;
    sub_24FA08(q14);
    char *q15 = (char *)p0 + 0xAB8;
    sub_24FA08(q15);
    char *q16 = (char *)p0 + 0xB64;
    sub_24FA08(q16);
    char *q17 = (char *)p0 + 0xC10;
    sub_24FA08(q17);
    struct sub_26BD38_s1 *q18 = (struct sub_26BD38_s1 *)((char *)p0 + 0xCE0);
    q18->f_0 = -1;
    q18->f_8 = 1;
    q18->f_4 = g_10731D00->f_b4;
    p0->f_cd4 = -1;
    p0->f_cdc = -1.0f;
}
