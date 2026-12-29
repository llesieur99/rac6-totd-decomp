/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_468A50`
 * Address  : 0x00468A50
 * Extent   : 0x00468A50 .. 0x00468B50 (256 bytes, 64 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F208`, at 0x0024F208 (disc)
 * Callee   : `sub_24F6D8`, at 0x0024F6D8 (disc)
 * Callee   : `sub_252698`, at 0x00252698 (disc)
 * Callee   : `sub_253048`, at 0x00253048 (disc)
 * Callee   : `sub_26A510`, at 0x0026A510 (disc)
 * Callee   : `sub_46A3C8`, at 0x0046A3C8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A5FA0 (disc), the TOC entry it reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 256 bytes at
 *            0x00468A50 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A5FA0.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_468A50.cpp
 *     disc: match: 256 bytes at 0x468A50, and its TOC entries at 0x8A5FA0
 *
 * What the code does
 * ------------------
 * It calls `sub_46A3C8`. It tests `r0 != 0 && r0->f_40 != 0`: when it
 * holds, it calls `sub_24F208` and tests again.
 *
 * The extent
 * ----------
 * A frame and six calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24F208` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_24F6D8` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_252698` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).  `sub_253048` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r10,0x6080(r2)`.  The base is the module descriptor's for this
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
 * * The arguments of `sub_24F6D8`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7` is its own.
 * * The arguments of `sub_253048`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_468A50_s0`, `struct sub_468A50_s1`,
 *   `struct sub_468A50_s2`, `struct sub_468A50_s3` stand for what a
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
 * * The name.  `sub_468A50` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_468A50_s0;
struct sub_468A50_s1;
struct sub_468A50_s2;
struct sub_468A50_s3;
struct sub_468A50_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_468A50_s1 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_468A50_s2 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_468A50_s3 {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0xC8];
    float f_e0;
    char pad_e4[0x4];
    unsigned char f_e8;
    char pad_e9[0x3];
    float f_ec;
};

extern "C" {
extern struct sub_468A50_s2 g_10731D00[];
extern unsigned char sub_24F208(void *, int);
extern void sub_24F6D8(unsigned int, int);
extern char *sub_252698(unsigned int);
extern void sub_253048(void *, int);
extern void sub_26A510(void *);
extern char *sub_46A3C8(void *);
}

extern "C" void sub_468A50(struct sub_468A50_s3 *p0)
{
    struct sub_468A50_s1 *r0 = (struct sub_468A50_s1 *)(sub_46A3C8(p0));
    if (r0 != 0 && r0->f_40 != 0) {
        unsigned char r1 = sub_24F208(r0->f_40, 0xB9);
        if (r1 != 0) {
            char *r2 = sub_252698((unsigned int)r0->f_40);
            char *q0 = r2 + 0x3A0;
            sub_26A510(q0);
            char *q1 = (char *)p0 + 0xE4;
            p0->f_ec = 0.0f;
            p0->f_e0 = 0.0f;
            sub_253048(q1, 0);
            p0->f_e8 = 0;
            sub_24F6D8(p0->f_14, 0);
            struct sub_468A50_s0 *q2 =
                (struct sub_468A50_s0 *)((char *)p0 + 0x20);
            q2->f_0 = 0;
            q2->f_8 = 1;
            q2->f_4 = g_10731D00->f_b4;
        }
    }
}
