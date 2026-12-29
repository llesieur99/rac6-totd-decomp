/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls eight functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_666E00`
 * Address  : 0x00666E00
 * Extent   : 0x00666E00 .. 0x00666EB8 (184 bytes, 46 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_667370`, at 0x00667370 (disc)
 * Callee   : `sub_668698`, at 0x00668698 (disc)
 * Callee   : `sub_66E3A8`, at 0x0066E3A8 (disc)
 * Callee   : `sub_677818`, at 0x00677818 (disc)
 * Callee   : `sub_67EB10`, at 0x0067EB10 (disc)
 * Callee   : `sub_67F2F8`, at 0x0067F2F8 (disc)
 * Callee   : `sub_6849E0`, at 0x006849E0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A9DC4 (disc), the TOC entry it reads
 * Strings  : 0x1002AAD0 (disc), the file's string literals
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 184 bytes at
 *            0x00666E00 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008A9DC4 and the linked strings are
 *            the disc's bytes at 0x1002AAD0.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_666E00.cpp
 *     disc: match: 184 bytes at 0x666E00, and its TOC entries at 0x8A9DC4,
 *       and its strings at 0x1002AAD0
 *
 * What the code does
 * ------------------
 * It calls `sub_667370` and `sub_67EB10` and writes one field. It tests
 * `r1 != 0`: when it holds, it calls `sub_66E3A8` and `sub_677818` and
 * `sub_6849E0` and `sub_67F2F8` and `sub_668698` and a function through a
 * pointer.
 *
 * The extent
 * ----------
 * A frame and eight calls.  The start is in the module descriptor; the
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
 * `lwz r4,-0x6098(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a string is
 * relocated to the literal of the source, which the compiler writes with
 * the file's other strings, each on eight bytes, in the order of their
 * first use; the link places them at 0x1002AAD0, the `Strings` line, and
 * the gate compares their bytes with the disc's.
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
 *   `struct sub_666E00_s0`, `struct sub_666E00_s1` stand for what a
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
 * * The name.  `sub_666E00` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_666E00_s0;
struct sub_666E00_s1;
struct sub_666E00_s0 {
    char pad_0[0x1C];
    char *f_1c;
};
struct sub_666E00_s1 {
    struct sub_666E00_s0 *f_0;
    unsigned int f_4;
};

extern "C" {
extern void sub_667370(void *);
extern void sub_668698(unsigned int, int);
extern void sub_66E3A8(void *);
extern void sub_677818(unsigned int);
extern unsigned int sub_67EB10(void);
extern void sub_67F2F8(unsigned int);
extern void sub_6849E0(unsigned int);
}

extern "C" void sub_666E00(struct sub_666E00_s1 *p0)
{
    char *q0 = (char *)p0 + 0x8;
    sub_667370(q0);
    unsigned int r1 = sub_67EB10();
    p0->f_4 = r1;
    if (r1 != 0) {
        sub_66E3A8((void *)r1);
        sub_677818(p0->f_4);
        sub_6849E0(p0->f_4);
        sub_67F2F8(p0->f_4);
        sub_668698(p0->f_4, -5);
        struct sub_666E00_s0 *v0 = p0->f_0;
        char *v1 = v0->f_1c;
        ((void (*)(void *, void *))v1)(p0, (char *)"math.randomseed(0.0);");
    }
}
