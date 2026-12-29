/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_23E3E8`
 * Address  : 0x0023E3E8
 * Extent   : 0x0023E3E8 .. 0x0023E4E0 (248 bytes, 62 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11C10`, at 0x00011C10 (disc)
 * Callee   : `sub_13530`, at 0x00013530 (disc)
 * Callee   : `sub_1E0DE8`, at 0x001E0DE8 (disc)
 * Callee   : `sub_1E1F78`, at 0x001E1F78 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00897B38 (disc), the TOC entry it reads
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 248 bytes at
 *            0x0023E3E8 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x00897B38.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_23E3E8.cpp
 *     disc: match: 248 bytes at 0x23E3E8, and its TOC entries at 0x897B38
 *
 * What the code does
 * ------------------
 * It calls `sub_1E1F78`. It tests `r0 == 0`: when it holds, it calls
 * `sub_11C10` and a function through a pointer and `sub_1E0DE8` and
 * `sub_13530` and writes two fields.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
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
 * The function reads one entry of the TOC, the first time with
 * `lwz r7,0x7C00(r2)`.  The base is the module descriptor's for this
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
 *   `struct sub_23E3E8_s0`, `struct sub_23E3E8_s1`,
 *   `struct sub_23E3E8_s2`, `struct sub_23E3E8_s3`,
 *   `struct sub_23E3E8_s4` stand for what a pointer points to: only the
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
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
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
 * * The name.  `sub_23E3E8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_23E3E8_s0;
struct sub_23E3E8_s1;
struct sub_23E3E8_s2;
struct sub_23E3E8_s3;
struct sub_23E3E8_s4;
struct sub_23E3E8_s0 {
    char pad_0[0x114BC];
    unsigned int f_114bc;
};
struct sub_23E3E8_s1 {
    char pad_0[0x6C];
    char *f_6c;
};
struct sub_23E3E8_s2 {
    char pad_0[0x68];
    char *f_68;
};
struct sub_23E3E8_s3 {
    char pad_0[0x4C];
    char *f_4c;
};
struct sub_23E3E8_s4 {
    struct sub_23E3E8_s3 *f_0;
    char pad_4[0x18];
    unsigned char f_1c;
    char pad_1d[0x1753];
    unsigned char f_1770;
};

extern "C" {
extern struct sub_23E3E8_s0 g_101EFB20[];
extern void sub_11C10(void *);
extern void sub_13530(void *);
extern char *sub_1E0DE8(void *);
extern unsigned char sub_1E1F78(void);
}

extern "C" void sub_23E3E8(struct sub_23E3E8_s4 *p0)
{
    unsigned char r0 = sub_1E1F78();
    char *q0 = (char *)p0 + 0x2C;
    if (r0 == 0) {
        p0->f_1c = 1;
        p0->f_1770 = 1;
        sub_11C10(q0);
        struct sub_23E3E8_s1 *v0 = (struct sub_23E3E8_s1 *)p0->f_0;
        char *v1 = v0->f_6c;
        ((void (*)(void *))v1)(p0);
        struct sub_23E3E8_s2 *v2 = (struct sub_23E3E8_s2 *)p0->f_0;
        char *v3 = v2->f_68;
        ((void (*)(void *))v3)(p0);
        char *r4 = sub_1E0DE8(p0);
        char *q1 = r4 + 0x36E0;
        sub_13530(q1);
        struct sub_23E3E8_s3 *v4 = p0->f_0;
        char *v5 = v4->f_4c;
        ((void (*)(void *, unsigned int))v5)(p0, g_101EFB20->f_114bc);
    }
}
