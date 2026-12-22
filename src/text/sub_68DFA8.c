/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a loop and three tests: it calls `sub_68FFA0`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0068DFA8
 * Extent   : 0x0068DFA8 .. 0x0068E0A0 (248 bytes, 62 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_68FFA0`, at 0x0068FFA0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AA308 (disc), the TOC entry it reads
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 248 bytes at
 *            0x0068DFA8 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008AA308.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entry at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_68DFA8.c
 *     disc: match: 248 bytes at 0x68DFA8, and its TOC entries at 0x8AA308
 *
 * What the code does
 * ------------------
 * It looks an entry up in a table by its handle, with a routine the
 * compiler put in line. It writes one field. It tests `p1 != 0`: when it
 * holds, it calls `sub_68FFA0` and tests again.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.  Its last 4 bytes are a `nop` the assembler writes, and the disc
 * has it before the next function: the compiler aligns on eight bytes the
 * head of a loop and a label only a branch reaches (`.p2align 3`), the
 * function's section takes that alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r5,-0x5B54(r2)`.  The base is the module descriptor's for this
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
 * * The arguments of `sub_68FFA0`.  The code hands it two, more than the
 *   one its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r4` before the call, and
 *   the compiler keeps no value nothing uses.
 * * The routine in line.  `sub_68DFA8_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_68DFA8_table` and `struct sub_68DFA8_item`, and the
 *   fields the code does not reach are not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_68DFA8_s0`, `struct sub_68DFA8_s1`,
 *   `struct sub_68DFA8_s2` stand for what a pointer points to: only the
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
 * * The loop.  Its form - `for` when it counts down the count register,
 *   `while` when its test comes first, `do` ... `while` when the first
 *   round runs at once - and the width and signedness of its test are the
 *   code's, and give the disc's layout of the blocks.  Its variables are
 *   the values a round hands to the next, named by their order (`x`); the
 *   authors may have walked the same values another way - an index rather
 *   than a pointer, a count kept apart - that gives the same bytes.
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
 * * The name.  `sub_68DFA8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_68DFA8_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_68DFA8_table {
    struct sub_68DFA8_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_68DFA8_s0;
struct sub_68DFA8_s1;
struct sub_68DFA8_s2;
struct sub_68DFA8_s0 {
    unsigned int f_0;
    unsigned int f_4;
};
struct sub_68DFA8_s1 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_68DFA8_s2 {
    char pad_0[0x40];
    unsigned int f_40;
    char pad_44[0x24];
    unsigned int f_68;
};

extern struct sub_68DFA8_table g_1064FC80[];
extern char *sub_68FFA0(unsigned int, int);

static inline char *sub_68DFA8_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_68DFA8_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

void sub_68DFA8(struct sub_68DFA8_s2 *p0, int p1)
{
    p0->f_68 = (p0->f_68 & 0xFFFFFFFE);
    if (p1 != 0) {
        struct sub_68DFA8_s0 *r0 = sub_68FFA0(p0->f_40, 0xBB);
        if (r0 != 0 && r0->f_4 != 0) {
            int x2 = 0;
            int x3 = 0;
            do {
                struct sub_68DFA8_s1 *v0 =
                    sub_68DFA8_find(*(const unsigned int *)((x3 + r0->f_0)
                            + 0x10));
                if (v0 != 0) {
                    v0->f_68 = (v0->f_68 & 0xFFFFFFFE);
                }
                x2++;
                x3 += 0x30;
            } while (r0->f_4 > x2);
        }
    }
}
