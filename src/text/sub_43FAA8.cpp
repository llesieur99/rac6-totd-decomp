/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_43FAA8`
 * Address  : 0x0043FAA8
 * Extent   : 0x0043FAA8 .. 0x0043FBD0 (296 bytes, 74 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24EC28`, at 0x0024EC28 (disc)
 * Callee   : `sub_440200`, at 0x00440200 (disc)
 * Callee   : `sub_4930C0`, at 0x004930C0 (disc)
 * Callee   : `sub_494348`, at 0x00494348 (disc)
 * Callee   : `sub_51F9E0`, at 0x0051F9E0 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A54DC, 0x008A54E0, 0x008A54E4, 0x008A54E8 (disc),
 *            the slots of the four TOC entries it reads
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 296 bytes at
 *            0x0043FAA8 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_43FAA8.cpp
 *     disc: match: 296 bytes at 0x43FAA8, and its TOC entries at 0x8A54DC,
 *       0x8A54E0, 0x8A54E4, 0x8A54E8
 *
 * What the code does
 * ------------------
 * It looks an entry up in a table by its handle, with a routine the
 * compiler put in line. It calls `sub_440200` and writes four fields. It
 * tests `v0 != 0`: when it holds, it calls `sub_51F9E0` and `sub_24EC28`
 * and `sub_4930C0`, writes one field and tests again.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24EC28` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * Its last 4 bytes are a `nop` the assembler writes, and the disc has it
 * before the next function: the compiler aligns on eight bytes a label
 * only a branch reaches (`.p2align 3`), the function's section takes that
 * alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lwz r7,0x55BC(r2)`; they follow each other, but the code first reads
 * them in another order than the disc lays them.  The compiler writes a
 * file's entries in the order of their first use, so another function of
 * the game's file reads one of them first, or the compiler's order of
 * their first use is not the code's.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * each slot is the base plus a displacement of the code, the `Slots`
 * line.  The gate compiles the file to the compiler's assembly, gives
 * each entry (`.tc32`) a section of its own, and links each at the slot
 * of the `Slots` line that holds its value on the disc, one slot each;
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds a constant is the constant itself, so the literal
 * of the source is checked bit for bit.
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
 * * The arguments of `sub_24EC28`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7`, `r8` is its own.
 * * The arguments of `sub_51F9E0`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r5`, `r6` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The routine in line.  `sub_43FAA8_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_43FAA8_table` and `struct sub_43FAA8_item`, and the
 *   fields the code does not reach are not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_43FAA8_s0`, `struct sub_43FAA8_s1`,
 *   `struct sub_43FAA8_s2` stand for what a pointer points to: only the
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
 * * The name.  `sub_43FAA8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_43FAA8_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_43FAA8_table {
    struct sub_43FAA8_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_43FAA8_s0;
struct sub_43FAA8_s1;
struct sub_43FAA8_s2;
struct sub_43FAA8_s0 {
    char pad_0[0x54];
    struct sub_43FAA8_s1 *f_54;
    char pad_58[0x10];
    unsigned int f_68;
};
struct sub_43FAA8_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_43FAA8_s2 {
    char pad_0[0xA0];
    unsigned int f_a0;
    unsigned int f_a4;
    char pad_a8[0x4];
    unsigned int f_ac;
    unsigned int f_b0;
    char pad_b4[0x104];
    unsigned int f_1b8;
};

extern "C" {
extern struct sub_43FAA8_table g_1064FC80[];
extern void sub_24EC28(void *, int);
extern void sub_440200(void *);
extern int sub_4930C0(void *, int, int);
extern void sub_494348(void *, void *, float, float, float);
extern void sub_51F9E0(void *);
}

static inline char *sub_43FAA8_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_43FAA8_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_43FAA8(struct sub_43FAA8_s2 *p0)
{
    sub_440200(p0);
    p0->f_a0 = 4;
    p0->f_a4 = 0x18A;
    p0->f_ac = 1;
    p0->f_b0 = 0xD;
    struct sub_43FAA8_s0 *v0 =
        (struct sub_43FAA8_s0 *)(sub_43FAA8_find(p0->f_1b8));
    if (v0 != 0) {
        sub_51F9E0(v0);
        v0->f_68 = (v0->f_68 & 0xFFFFFFFD);
        sub_24EC28(v0, 0);
        int r3 = sub_4930C0(v0, 0x29, 0);
        if (r3 != -1) {
            struct sub_43FAA8_s1 *v1 = v0->f_54;
            sub_494348(v0, (void *)((r3 << 5) + v1->f_40), 0.0f, 1.0f, 0.05f);
        }
    }
}
