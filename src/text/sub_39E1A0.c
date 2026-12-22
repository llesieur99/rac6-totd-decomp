/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a loop and two tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0039E1A0
 * Extent   : 0x0039E1A0 .. 0x0039E2D8 (312 bytes, 78 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F658`, at 0x0024F658 (disc)
 * Callee   : `sub_2509D8`, at 0x002509D8 (disc)
 * Callee   : `sub_251848`, at 0x00251848 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A2D78 (disc), the TOC entry it reads
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 312 bytes at
 *            0x0039E1A0 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A2D78.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_39E1A0.c
 *     disc: match: 312 bytes at 0x39E1A0, and its TOC entries at 0x8A2D78
 *
 * What the code does
 * ------------------
 * It looks an entry up in a table by its handle, with a routine the
 * compiler put in line. It tests `p0->f_c0 != -1`: when it holds, it
 * calls `sub_2509D8` and tests again.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24F658` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_2509D8` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_251848` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).  Its last 4 bytes are a `nop`
 * the assembler writes, and the disc has it before the next function: the
 * compiler aligns on eight bytes the head of a loop and a label only a
 * branch reaches (`.p2align 3`), the function's section takes that
 * alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r28,0x2E58(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a global is
 * relocated to the global, which the link places at its disc address.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 176 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The arguments of `sub_24F658`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7`, `r8`, `r9` is its own.
 * * The arguments of `sub_251848`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r5`, `r8` is its own.
 * * The routine in line.  `sub_39E1A0_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_39E1A0_table` and `struct sub_39E1A0_item`, and the
 *   fields the code does not reach are not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_39E1A0_s0`, `struct sub_39E1A0_s1`,
 *   `struct sub_39E1A0_s2`, `struct sub_39E1A0_s3`,
 *   `struct sub_39E1A0_s4` stand for what a pointer points to: only the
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
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_39E1A0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_39E1A0_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_39E1A0_table {
    struct sub_39E1A0_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_39E1A0_s0;
struct sub_39E1A0_s1;
struct sub_39E1A0_s2;
struct sub_39E1A0_s3;
struct sub_39E1A0_s4;
struct sub_39E1A0_s0 {
    char pad_0[0x10];
    float f_10;
    float f_14;
};
struct sub_39E1A0_s1 {
    char pad_0[0x40];
    struct sub_39E1A0_s2 *f_40;
};
struct sub_39E1A0_s2 {
    char pad_0[0x14];
    struct sub_39E1A0_s3 *f_14;
};
struct sub_39E1A0_s3 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_39E1A0_s4 {
    char pad_0[0xC0];
    unsigned int f_c0;
};

extern struct sub_39E1A0_table g_1064FC80[];
extern int sub_24F658(char *, char *);
extern int sub_2509D8(int, unsigned int *);
extern char *sub_251848(int);

static inline char *sub_39E1A0_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_39E1A0_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

void sub_39E1A0(struct sub_39E1A0_s4 *p0, float f0, float f1)
{
    unsigned int l0;
    if (p0->f_c0 != -1) {
        int r0 = sub_2509D8((unsigned short)p0->f_c0, &l0);
        if (r0 != 0) {
            int x27 = 0;
            do {
                struct sub_39E1A0_s1 *v0 =
                    sub_39E1A0_find(*(const unsigned int *)(((x27 << 2)
                            + l0)));
                struct sub_39E1A0_s2 *v1 = v0->f_40;
                struct sub_39E1A0_s0 *r1 = sub_251848(0x6C0);
                char *q0 = (char *)v1 + 0x8;
                r1->f_14 = f0;
                r1->f_10 = f1;
                struct sub_39E1A0_s3 *v2 = v1->f_14;
                v2->f_68 = (v2->f_68 | 0x4000000);
                int r2 = sub_24F658(q0, r1);
                x27++;
            } while (r0 != x27);
        }
    }
}
