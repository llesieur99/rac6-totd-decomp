/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_2513F8` and `sub_24F288`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_3A4E38`
 * Address  : 0x003A4E38
 * Extent   : 0x003A4E38 .. 0x003A4ECC (148 bytes, 37 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F288`, at 0x0024F288 (disc)
 * Callee   : `sub_2513F8`, at 0x002513F8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A2FF4 (disc), the TOC entry it reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 148 bytes at
 *            0x003A4E38 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A2FF4.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_3A4E38.cpp
 *     disc: match: 148 bytes at 0x3A4E38, and its TOC entries at 0x8A2FF4
 *
 * What the code does
 * ------------------
 * It calls `sub_2513F8` and `sub_24F288` and writes eight fields.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24F288` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_2513F8` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r11,0x30D4(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a global is
 * relocated to the global, which the link places at its disc address.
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
 * * The arguments of `sub_24F288`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r5`, `r9` is its own.
 * * The arguments of `sub_2513F8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7`, `r8`, `r10` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_3A4E38_s0`, `struct sub_3A4E38_s1`,
 *   `struct sub_3A4E38_s2`, `struct sub_3A4E38_s3`,
 *   `struct sub_3A4E38_s4` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_3A4E38` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_3A4E38_s0;
struct sub_3A4E38_s1;
struct sub_3A4E38_s2;
struct sub_3A4E38_s3;
struct sub_3A4E38_s4;
struct sub_3A4E38_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_3A4E38_s1 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_3A4E38_s2 {
    char pad_0[0x10];
    unsigned int f_10;
};
struct sub_3A4E38_s3 {
    char pad_0[0x54];
    struct sub_3A4E38_s2 *f_54;
};
struct sub_3A4E38_s4 {
    char pad_0[0x14];
    struct sub_3A4E38_s3 *f_14;
    char pad_18[0x4C];
    unsigned int f_64;
    char pad_68[0x1C];
    unsigned char f_84;
    unsigned char f_85;
    unsigned char f_86;
};

extern "C" {
extern struct sub_3A4E38_s1 g_10731D00[];
extern void sub_24F288(void *);
extern void sub_2513F8(void *);
}

extern "C" void sub_3A4E38(struct sub_3A4E38_s4 *p0)
{
    struct sub_3A4E38_s3 *v0 = p0->f_14;
    struct sub_3A4E38_s2 *v1 = v0->f_54;
    v1->f_10 = (v1->f_10 | 2);
    sub_2513F8(p0);
    struct sub_3A4E38_s0 *q0 = (struct sub_3A4E38_s0 *)((char *)p0 + 0x20);
    char *q1 = (char *)p0 + 0x30;
    q0->f_0 = 0;
    q0->f_8 = 1;
    q0->f_4 = g_10731D00->f_b4;
    sub_24F288(q1);
    p0->f_64 = 0;
    p0->f_84 = 0;
    p0->f_85 = 0;
    p0->f_86 = 0;
}
