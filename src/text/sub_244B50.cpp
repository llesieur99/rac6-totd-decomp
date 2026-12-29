/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls `sub_106F0`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_244B50`
 * Address  : 0x00244B50
 * Extent   : 0x00244B50 .. 0x00244C40 (240 bytes, 60 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_106F0`, at 0x000106F0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00897CC0, 0x00897CEC (disc),
 *            the slots of the two TOC entries it reads
 * Global   : `g_101E72B8`, at 0x101E72B8 (disc)
 * Global   : `g_101E7C14`, at 0x101E7C14 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 240 bytes at
 *            0x00244B50 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_244B50.cpp
 *     disc: match: 240 bytes at 0x244B50, and its TOC entries at 0x897CC0,
 *       0x897CEC
 *
 * What the code does
 * ------------------
 * It calls `sub_106F0`. It tests `p0->f_10 != 0`: when it holds, it
 * writes two fields and moves its variable on; otherwise it writes one
 * field and moves its variable on. It writes one field.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.  Its last 4 bytes are a `nop` the assembler writes, and the disc
 * has it before the next function: the compiler aligns on eight bytes a
 * label only a branch reaches (`.p2align 3`), the function's section
 * takes that alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lwz r9,0x7DB4(r2)`; they do not follow each other.  The compiler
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
 * entry that holds the address of a global is relocated to the global,
 * which the link places at its disc address.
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
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_244B50_s0`, `struct sub_244B50_s1`,
 *   `struct sub_244B50_s2` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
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
 * * The name.  `sub_244B50` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_244B50_s0;
struct sub_244B50_s1;
struct sub_244B50_s2;
struct sub_244B50_s0 {
    unsigned int f_0;
};
struct sub_244B50_s1 {
    char pad_0[0x108];
    char *f_108;
};
struct sub_244B50_s2 {
    unsigned int f_0;
    unsigned int f_4;
    char *f_8;
    unsigned int f_c;
    unsigned char f_10;
};

extern "C" {
extern struct sub_244B50_s0 g_101E72B8[];
extern struct sub_244B50_s1 g_101E7C14[];
extern void sub_106F0(unsigned long long,
                      void *,
                      void *,
                      int,
                      int,
                      void *,
                      int,
                      int);
}

extern "C" void sub_244B50(struct sub_244B50_s2 *p0)
{
    unsigned int x0;
    char *v0 = g_101E7C14->f_108;
    char *q0 = v0 + 0x134;
    char *q1 = v0 + 0x144;
    sub_106F0(((unsigned long long)(unsigned int)g_101E72B8 + 0x90),
              q1,
              q0,
              0,
              0,
              p0,
              0,
              0);
    if (p0->f_10 != 0) {
        p0->f_10 = 1;
        x0 =
            (((((p0->f_0 + p0->f_4) - p0->f_c) - 0x60000) + 0x4710)
                    & 0xFFFFFFF0);
        p0->f_c =
            (p0->f_4
                    - ((((((p0->f_0 + p0->f_4) - p0->f_c) - 0x60000) + 0x4710)
                            & 0xFFFFFFF0) - p0->f_0));
    } else {
        char *v1 = p0->f_8;
        p0->f_8 =
            (char *)((((unsigned int)(v1 + 0xF) & 0xFFFFFFF0) + 0x60000)
                    - 0x4710);
        x0 = (((unsigned int)(v1 + 0xF) & 0xFFFFFFF0) + p0->f_0);
    }
    g_101E72B8->f_0 = x0;
}
