/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1FE598`
 * Address  : 0x001FE598
 * Extent   : 0x001FE598 .. 0x001FE678 (224 bytes, 56 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_135E0`, at 0x000135E0 (disc)
 * Callee   : `sub_13E60`, at 0x00013E60 (disc)
 * Callee   : `sub_1FD728`, at 0x001FD728 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00895D64 (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 224 bytes at
 *            0x001FE598 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x00895D64.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1FE598.cpp
 *     disc: match: 224 bytes at 0x1FE598, and its TOC entries at 0x895D64
 *
 * What the code does
 * ------------------
 * It calls `sub_1FD728`. It tests `(int)r0 != 0`: when it holds, it
 * returns `1`; otherwise it calls `sub_135E0` and a function through a
 * pointer, tests again and returns `(unsigned char)r3`. It returns an
 * `int`.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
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
 * `lfs f1,0x5E2C(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds a constant is the constant
 * itself, so the literal of the source is checked bit for bit.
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
 * * The arguments of `sub_13E60`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_1FE598_s0`, `struct sub_1FE598_s1`,
 *   `struct sub_1FE598_s2` stand for what a pointer points to: only the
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
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_1FE598` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1FE598_s0;
struct sub_1FE598_s1;
struct sub_1FE598_s2;
struct sub_1FE598_s0 {
    char pad_0[0x7C];
    char *f_7c;
};
struct sub_1FE598_s1 {
    struct sub_1FE598_s0 *f_0;
};
struct sub_1FE598_s2 {
    char pad_0[0x14];
    struct sub_1FE598_s1 *f_14;
};

extern "C" {
extern unsigned char sub_135E0(void *, int, float);
extern unsigned char sub_13E60(void *);
extern unsigned char sub_1FD728(void *);
}

extern "C" int sub_1FE598(struct sub_1FE598_s2 *p0)
{
    unsigned char r0 = sub_1FD728(p0);
    if ((int)r0 != 0) {
        return 1;
    } else {
        char *v0 = (char *)p0->f_14;
        char *q0 = v0 + 0x2C;
        unsigned char r1 = sub_135E0(q0, 0, -1.0f);
        if ((int)r1 == 0) {
            char *v1 = (char *)p0->f_14;
            char *q1 = v1 + 0x1340;
            unsigned char r2 = sub_13E60(q1);
            if ((int)r2 == 0) {
                return 0;
            }
        }
        struct sub_1FE598_s1 *v2 = p0->f_14;
        struct sub_1FE598_s0 *v3 = v2->f_0;
        char *v4 = v3->f_7c;
        unsigned char r3 = ((unsigned char (*)(void *, int))v4)(v2, 0x1D7);
        return (unsigned char)r3;
    }
}
