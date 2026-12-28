/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_38E930`
 * Address  : 0x0038E930
 * Extent   : 0x0038E930 .. 0x0038EA60 (304 bytes, 76 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24EF48`, at 0x0024EF48 (disc)
 * Callee   : `sub_24F2A8`, at 0x0024F2A8 (disc)
 * Callee   : `sub_24F878`, at 0x0024F878 (disc)
 * Callee   : `sub_250118`, at 0x00250118 (disc)
 * Callee   : `sub_250208`, at 0x00250208 (disc)
 * Callee   : `sub_252788`, at 0x00252788 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A2598 (disc), the first of the two TOC entries it reads
 * Global   : `g_10675610`, at 0x10675610 (disc)
 * Global   : `g_10690580`, at 0x10690580 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 304 bytes at
 *            0x0038E930 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A2598.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_38E930.cpp
 *     disc: match: 304 bytes at 0x38E930, and its TOC entries at 0x8A2598
 *
 * What the code does
 * ------------------
 * It tests `v0->f_10 != 0`: when it holds, it moves its variables on;
 * otherwise it moves its variables on. It tests `s0 != 0`: when it holds,
 * it calls `sub_24EF48`; otherwise it calls `sub_250208` and `sub_24F878`
 * and writes four fields. It calls `sub_24F2A8` and `sub_252788` and
 * `sub_250118`. It tests `v0->f_10 != 0`: when it holds, it writes two
 * fields; otherwise it writes one field.
 *
 * The extent
 * ----------
 * A frame and six calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24EF48` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_24F2A8` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_24F878` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).  `sub_250118` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_250208` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).  `sub_252788` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r9,0x2678(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The arguments of `sub_24EF48`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_250208`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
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
 *   `struct sub_38E930_s0`, `struct sub_38E930_s1`,
 *   `struct sub_38E930_s2`, `struct sub_38E930_s3` stand for what a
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_38E930` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_38E930_s0;
struct sub_38E930_s1;
struct sub_38E930_s2;
struct sub_38E930_s3;
struct sub_38E930_s0 {
    char pad_0[0x2D8];
    unsigned int f_2d8;
    unsigned int f_2dc;
    unsigned int f_2e0;
    unsigned int f_2e4;
};
struct sub_38E930_s1 {
    struct sub_38E930_s2 *f_0;
};
struct sub_38E930_s2 {
    char pad_0[0x8];
    unsigned int f_8;
    unsigned int f_c;
    unsigned char f_10;
};
struct sub_38E930_s3 {
    char pad_0[0x48];
    unsigned int f_48;
};

extern "C" {
extern struct sub_38E930_s0 g_10675610[];
extern struct sub_38E930_s1 g_10690580[];
extern void sub_24EF48(unsigned int);
extern void sub_24F2A8(void);
extern void sub_24F878(unsigned int);
extern void sub_250118(void);
extern void sub_250208(int);
extern void sub_252788(unsigned int);
}

extern "C" void sub_38E930(struct sub_38E930_s3 *p0, int p1)
{
    unsigned int x0;
    unsigned int x1;
    struct sub_38E930_s2 *v0 = g_10690580->f_0;
    if (v0->f_10 != 0) {
        x0 = v0->f_c;
        x1 = v0->f_c;
    } else {
        x0 = v0->f_8;
        x1 = v0->f_8;
    }
    int s0 = p1 & 0xFF;
    if (s0 != 0) {
        sub_24EF48(p0->f_48);
    } else {
        sub_250208(0);
        g_10675610->f_2e0 = s0;
        g_10675610->f_2e4 = s0;
        g_10675610->f_2d8 = s0;
        g_10675610->f_2dc = s0;
        sub_24F878(p0->f_48);
    }
    sub_24F2A8();
    sub_252788(p0->f_48);
    sub_250118();
    if (v0->f_10 != 0) {
        v0->f_c = x0;
        v0->f_10 = 1;
    } else {
        v0->f_8 = x1;
    }
}
