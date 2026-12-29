/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls `sub_48F578` and `sub_48F5D8`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_495CB8`
 * Address  : 0x00495CB8
 * Extent   : 0x00495CB8 .. 0x00495DC0 (264 bytes, 66 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_48F578`, at 0x0048F578 (disc)
 * Callee   : `sub_48F5D8`, at 0x0048F5D8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A6B2C (disc), the TOC entry it reads
 * Global   : `g_103740A0`, at 0x103740A0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 264 bytes at
 *            0x00495CB8 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A6B2C.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_495CB8.cpp
 *     disc: match: 264 bytes at 0x495CB8, and its TOC entries at 0x8A6B2C
 *
 * What the code does
 * ------------------
 * It tests `p0->f_b84 != 0`: when it holds, it writes two fields;
 * otherwise it writes three fields. It tests `p1->f_28 != 0`: when it
 * holds, it calls `sub_48F578`. It calls `sub_48F5D8` and writes four
 * fields.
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
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r3,0x6C0C(r2)`.  The base is the module descriptor's for this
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
 * * The arguments of `sub_48F578`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r7`, `r9` is its own.
 * * The arrays.  The code adds a sign-extended index to a base and keeps
 *   a displacement in the access: the element of an array member, which
 *   GCC adds to its base in 64 bits, where a pointer plus an integer is
 *   summed on 32 bits and extended again (`clrldi`).
 *   `struct sub_495CB8_a0` stands for what holds the array: GCC keeps the
 *   part of a member's offset that is a multiple of 16 with the index and
 *   the rest in the displacement, so the offsets are chosen to give the
 *   disc's split (docs/COMPILER.md, an element of an array member); the
 *   array's length, and the layout around it, are not known, and `[1]` is
 *   written.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_495CB8_b1`, `struct sub_495CB8_s0`,
 *   `struct sub_495CB8_s1`, `struct sub_495CB8_s2`,
 *   `struct sub_495CB8_s3`, `struct sub_495CB8_s4`,
 *   `struct sub_495CB8_s5`, `struct sub_495CB8_s6` stand for what a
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
 * * The name.  `sub_495CB8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_495CB8_s0;
struct sub_495CB8_s1;
struct sub_495CB8_s2;
struct sub_495CB8_s3;
struct sub_495CB8_s4;
struct sub_495CB8_s5;
struct sub_495CB8_s6;
struct sub_495CB8_s0 {
    char pad_0[0x44];
    unsigned int f_44;
    char pad_48[0xC];
    unsigned int f_54;
};
struct sub_495CB8_s1 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_495CB8_s2 {
    unsigned int f_0;
};
struct sub_495CB8_s3 {
    unsigned int f_0;
};
struct sub_495CB8_s4 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_495CB8_s5 {
    char pad_0[0xB84];
    struct sub_495CB8_s4 *f_b84;
    char pad_b88[0x18];
    char *f_ba0;
};
struct sub_495CB8_s6 {
    unsigned int f_0;
    char pad_4[0x24];
    unsigned int f_28;
    char pad_2c[0x2C];
    union {
        unsigned int u;
        unsigned short h[2];
    } f_58;
};

extern "C" {
extern struct sub_495CB8_s0 g_103740A0[];
extern void sub_48F578(void *, void *);
extern void sub_48F5D8(void *);
}

struct sub_495CB8_a0 {
    char f_0;
    char pad_1[0xB];
};

struct sub_495CB8_b1 {
    char pad_0[0xA00];
    struct sub_495CB8_a0 f_a00[1];
};

extern "C" void sub_495CB8(struct sub_495CB8_s5 *p0, struct sub_495CB8_s6 *p1)
{
    if (p0->f_b84 != 0) {
        struct sub_495CB8_s4 *t2 = p0->f_b84;
        p0->f_b84 = (struct sub_495CB8_s4 *)(&((struct sub_495CB8_b1
            *)p0)->f_a00[p1->f_58.h[1]]);
        p1->f_58.u = 0x2FFFF;
        ((struct sub_495CB8_s1 *)p0->f_b84)->f_4 = (unsigned int)t2;
        struct sub_495CB8_s2 *v1 = (struct sub_495CB8_s2 *)p0->f_b84;
        v1->f_0 = 0;
    } else {
        struct sub_495CB8_s4 *t1 = p0->f_b84;
        struct sub_495CB8_s4 *t0 = p0->f_b84;
        p0->f_b84 = (struct sub_495CB8_s4 *)(&((struct sub_495CB8_b1
            *)p0)->f_a00[p1->f_58.h[1]]);
        p1->f_58.u = 0x2FFFF;
        struct sub_495CB8_s3 *v2 = (struct sub_495CB8_s3 *)p0->f_b84;
        v2->f_0 = (unsigned int)t0;
        struct sub_495CB8_s4 *v3 = p0->f_b84;
        v3->f_4 = (unsigned int)t1;
    }
    char *q0 = (char *)p1 + 0x24;
    if (p1->f_28 != 0) {
        sub_48F578((void *)p1->f_28, q0);
    }
    sub_48F5D8(p1);
    g_103740A0->f_54 = (-1 + g_103740A0->f_54);
    p1->f_0 = g_103740A0->f_44;
    g_103740A0->f_44 = (unsigned int)p1;
    char *v4 = p0->f_ba0;
    p0->f_ba0 = (v4 - 0x1);
}
