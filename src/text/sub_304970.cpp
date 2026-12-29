/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with four tests: it calls `sub_25E938` and `sub_4F4490`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_304970`
 * Address  : 0x00304970
 * Extent   : 0x00304970 .. 0x00304A40 (208 bytes, 52 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_25E938`, at 0x0025E938 (disc)
 * Callee   : `sub_4F4490`, at 0x004F4490 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A011C, 0x008A0120, 0x008A0124 (disc),
 *            the slots of the three TOC entries it reads
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * Function : `sub_3048F0`, at 0x003048F0 (disc), its descriptor at 0x0086DFD0
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 208 bytes at
 *            0x00304970 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_304970.cpp
 *     disc: match: 208 bytes at 0x304970, and its TOC entries at 0x8A011C,
 *       0x8A0120, 0x8A0124
 *
 * What the code does
 * ------------------
 * It tests `p0->f_bc == 0`: when it holds, it calls `sub_25E938`. It
 * tests `g_101EFB20->f_31c != 0`: when it holds, it writes one field. It
 * tests `v1->f_6e != 0`: when it holds, it tests again.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * The TOC ------- The function reads three entries of the TOC, the first
 * time with `lwz r9,0x1FC(r2)`; they follow each other, but the code
 * first reads them in another order than the disc lays them.  The
 * compiler writes a file's entries in the order of their first use, so
 * another function of the game's file reads one of them first, or the
 * compiler's order of their first use is not the code's.  The base is the
 * module descriptor's for this function - one of the disc's three - and
 * the gate checks it; each slot is the base plus a displacement of the
 * code, the `Slots` line.  The gate compiles the file to the compiler's
 * assembly, gives each entry (`.tc32`) a section of its own, and links
 * each at the slot of the `Slots` line that holds its value on the disc,
 * one slot each; the SDK's linker computes the displacements from the
 * base, which it takes 0x8000 past the start of the output's `.got`.  The
 * bytes of the entries are compared too: an entry that holds the address
 * of a global is relocated to the global, which the link places at its
 * disc address; an entry that holds a constant is the constant itself, so
 * the literal of the source is checked bit for bit; an entry that holds
 * the address of a function holds its descriptor's - the function's name
 * - and the link places the name at the descriptor the disc has for it,
 * the `Function` line; the gate checks that this descriptor's first word
 * is the function's code and its second a TOC base.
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
 * * The arguments of `sub_25E938`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The arguments of `sub_4F4490`.  The code hands it seven, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r10` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_304970_s0`, `struct sub_304970_s1`,
 *   `struct sub_304970_s2` stand for what a pointer points to: only the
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
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_304970` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_304970_s0;
struct sub_304970_s1;
struct sub_304970_s2;
struct sub_304970_s0 {
    char pad_0[0x31C];
    unsigned int f_31c;
};
struct sub_304970_s1 {
    char pad_0[0x64];
    unsigned int f_64;
    unsigned int f_68;
    char pad_6c[0x2];
    unsigned char f_6e;
};
struct sub_304970_s2 {
    char pad_0[0x14];
    char *f_14;
    char pad_18[0x94];
    unsigned int f_ac;
    char pad_b0[0xC];
    char *f_bc;
};

extern "C" {
extern void sub_3048F0(void);
extern struct sub_304970_s0 g_101EFB20[];
extern void sub_25E938(void *, void *);
extern void sub_4F4490(int, void *, unsigned int, int, float, int, void *);
}

extern "C" void sub_304970(struct sub_304970_s2 *p0)
{
    char *q0 = (char *)p0 + 0xAC;
    if (p0->f_bc == 0) {
        char *v0 = p0->f_14;
        char *q1 = v0 + 0x30;
        sub_25E938(q0, q1);
    }
    if (g_101EFB20->f_31c != 0) {
        p0->f_ac = 1;
    }
    struct sub_304970_s1 *v1 = (struct sub_304970_s1 *)p0->f_14;
    if (v1->f_6e != 0) {
        char *q2 = (char *)v1 + 0x30;
        if ((v1->f_68 & 2) == 0) {
            sub_4F4490(0x62, (void *)sub_3048F0, v1->f_64, 0, 0.0f, 0, q2);
        }
    }
}
