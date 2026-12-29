/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_385508`
 * Address  : 0x00385508
 * Extent   : 0x00385508 .. 0x003855C0 (184 bytes, 46 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_360098`, at 0x00360098 (disc)
 * Callee   : `sub_385BA0`, at 0x00385BA0 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A222C (disc), the first of the two TOC entries it reads
 * Global   : `g_101B9EE8`, at 0x101B9EE8 (disc)
 * Global   : `g_101CB080`, at 0x101CB080 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 184 bytes at
 *            0x00385508 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A222C.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_385508.cpp
 *     disc: match: 184 bytes at 0x385508, and its TOC entries at 0x8A222C
 *
 * What the code does
 * ------------------
 * It calls `sub_385BA0` and a function through a pointer and
 * `sub_360098`.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r4,0x230C(r2)`.  The base is the module descriptor's for this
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
 *   `struct sub_385508_s0`, `struct sub_385508_s1`,
 *   `struct sub_385508_s2` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_385508` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_385508_s0;
struct sub_385508_s1;
struct sub_385508_s2;
struct sub_385508_s0 {
    char pad_0[0x111AC];
    float f_111ac;
    char pad_111b0[0x8];
    float f_111b8;
    char pad_111bc[0x8];
    float f_111c4;
    float f_111c8;
    float f_111cc;
    float f_111d0;
    float f_111d4;
    float f_111d8;
};
struct sub_385508_s1 {
    char pad_0[0x54];
    char *f_54;
};
struct sub_385508_s2 {
    struct sub_385508_s1 *f_0;
};

extern "C" {
extern struct sub_385508_s0 g_101B9EE8[];
extern char g_101CB080[];
extern void sub_360098(void *,
                       int,
                       float,
                       float,
                       float,
                       float,
                       float,
                       float,
                       float,
                       float,
                       int,
                       int);
extern void sub_385BA0(void *);
}

extern "C" void sub_385508(struct sub_385508_s2 *p0)
{
    sub_385BA0(p0);
    struct sub_385508_s1 *v0 = p0->f_0;
    char *v1 = v0->f_54;
    ((void (*)(void *, void *))v1)(p0, g_101CB080);
    char *q0 = (char *)p0 + 0x380;
    sub_360098(q0,
               0,
               g_101B9EE8->f_111b8,
               g_101B9EE8->f_111d8,
               g_101B9EE8->f_111c4,
               g_101B9EE8->f_111c8,
               g_101B9EE8->f_111cc,
               g_101B9EE8->f_111ac,
               g_101B9EE8->f_111d0,
               g_101B9EE8->f_111d4,
               0x7F00FF,
               -1);
}
