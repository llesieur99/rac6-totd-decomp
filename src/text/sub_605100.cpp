/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_605100`
 * Address  : 0x00605100
 * Extent   : 0x00605100 .. 0x006051C8 (200 bytes, 50 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5FD168`, at 0x005FD168 (disc)
 * Callee   : `sub_5FDAB8`, at 0x005FDAB8 (disc)
 * Callee   : `sub_602430`, at 0x00602430 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A8F8C (disc), the TOC entry it reads
 * Global   : `g_10712728`, at 0x10712728 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 200 bytes at
 *            0x00605100 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A8F8C.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_605100.cpp
 *     disc: match: 200 bytes at 0x605100, and its TOC entries at 0x8A8F8C
 *
 * What the code does
 * ------------------
 * It tests `p0->f_174 != 0`: when it holds, it calls `sub_5FD168` and
 * `sub_5FDAB8` and `sub_602430`, writes two fields and tests again.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r11,-0x6ED0(r2)`.  The base is the module descriptor's for this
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
 * * The arguments of `sub_5FDAB8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r5`, `r6`, `r7`, `r8`, `r9`, `r10` is its own.
 * * The arrays.  The code adds a sign-extended index to a base and keeps
 *   a displacement in the access: the element of an array member, which
 *   GCC adds to its base in 64 bits, where a pointer plus an integer is
 *   summed on 32 bits and extended again (`clrldi`).
 *   `struct sub_605100_a0`, `struct sub_605100_a1` stand for what holds
 *   the array: GCC keeps the part of a member's offset that is a multiple
 *   of 16 with the index and the rest in the displacement, so the offsets
 *   are chosen to give the disc's split (docs/COMPILER.md, an element of
 *   an array member); the array's length, and the layout around it, are
 *   not known, and `[1]` is written.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_605100_s0`, `struct sub_605100_s1`,
 *   `struct sub_605100_s2`, `struct sub_605100_s3`,
 *   `struct sub_605100_s4` stand for what a pointer points to: only the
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_605100` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_605100_a0 {
    char pad_0[0x20];
    unsigned char f_20;
    char pad_21[0x1F];
};
struct sub_605100_a1 {
    char pad_0[0xD];
    struct sub_605100_a0 a[1];
};

struct sub_605100_s0;
struct sub_605100_s1;
struct sub_605100_s2;
struct sub_605100_s3;
struct sub_605100_s4;
struct sub_605100_s0 {
    char pad_0[0x190];
    struct sub_605100_s2 *f_190;
};
struct sub_605100_s1 {
    char *f_0;
};
struct sub_605100_s2 {
    char pad_0[0x69];
    unsigned char f_69;
};
struct sub_605100_s3 {
    char pad_0[0x1580];
    char *f_1580;
    char pad_1584[0x2D];
    unsigned char f_15b1;
};
struct sub_605100_s4 {
    char pad_0[0x174];
    struct sub_605100_s3 *f_174;
};

extern "C" {
extern struct sub_605100_s1 g_10712728[];
extern char *sub_5FD168(void *);
extern void sub_5FDAB8(void *);
extern void sub_602430(int, void *);
}

extern "C" void sub_605100(struct sub_605100_s4 *p0)
{
    if (p0->f_174 != 0) {
        struct sub_605100_s0 *r0 =
            (struct sub_605100_s0 *)(sub_5FD168(p0->f_174));
        if ((r0->f_190)->f_69 != 0) {
            if ((p0->f_174)->f_1580 != 0) {
                ((struct sub_605100_a1 *)((p0->f_174)->f_1580))->a[(signed
                    char)(p0->f_174)->f_15b1 + 3].f_20 = 1;
            }
        } else {
        }
        sub_5FDAB8(p0->f_174);
        sub_602430(1, p0->f_174);
        p0->f_174 = 0;
        g_10712728->f_0 = (g_10712728->f_0 - 0x1);
    }
}
