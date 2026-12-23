/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00694D28
 * Extent   : 0x00694D28 .. 0x00694DF4 (204 bytes, 51 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5A75F0`, at 0x005A75F0 (disc)
 * Callee   : `sub_695140`, at 0x00695140 (disc)
 * Callee   : `sub_6C74D8`, at 0x006C74D8 (disc)
 * Callee   : `sub_6C7620`, at 0x006C7620 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AA440 (disc), the TOC entry it reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 204 bytes at
 *            0x00694D28 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008AA440.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_694D28.c
 *     disc: match: 204 bytes at 0x694D28, and its TOC entries at 0x8AA440
 *
 * What the code does
 * ------------------
 * It writes 5 into the byte at 0x0 of the member 0x48 bytes into its
 * first argument; it writes 0 into the 32-bit field at 0x104 of the
 * object its first argument points to. It calls `sub_5A75F0` and passes
 * it the address 0x48 bytes into its first argument. It writes six
 * fields, at offsets from 0x0 to 0x100 of two objects. It then calls
 * `sub_695140` and passes it two arguments: the address 0x8 bytes into
 * its first argument and its first argument. It then calls `sub_6C7620`
 * and passes it two arguments: the address 0x20 bytes into its first
 * argument and its first argument. It then calls `sub_6C74D8` and passes
 * it two arguments: the address 0x38 bytes into its first argument and
 * its first argument.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r11,-0x5A1C(r2)`.  The base is the module descriptor's for this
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
 * * The arguments of `sub_5A75F0`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8`, `r10` is its own.
 * * The arguments of `sub_695140`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_694D28_s0`, `struct sub_694D28_s1`,
 *   `struct sub_694D28_s2`, `struct sub_694D28_s3` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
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
 * * The name.  `sub_694D28` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_694D28_s0;
struct sub_694D28_s1;
struct sub_694D28_s2;
struct sub_694D28_s3;
struct sub_694D28_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_694D28_s1 {
    unsigned char f_0;
};
struct sub_694D28_s2 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_694D28_s3 {
    char pad_0[0xEC];
    unsigned int f_ec;
    unsigned int f_f0;
    char pad_f4[0xC];
    unsigned int f_100;
    unsigned int f_104;
};

extern struct sub_694D28_s2 g_10731D00[];
extern void sub_5A75F0(char *);
extern void sub_695140(char *, char *);
extern void sub_6C74D8(char *, char *);
extern void sub_6C7620(char *, char *);

void sub_694D28(struct sub_694D28_s3 *p0)
{
    struct sub_694D28_s1 *q0 = (struct sub_694D28_s1 *)((char *)p0 + 0x48);
    p0->f_104 = 0;
    q0->f_0 = 5;
    sub_5A75F0(q0);
    struct sub_694D28_s0 *q1 = (struct sub_694D28_s0 *)((char *)p0 + 0xE0);
    char *q2 = (char *)p0 + 0x8;
    q1->f_0 = 1;
    q1->f_8 = 1;
    q1->f_4 = g_10731D00->f_b4;
    p0->f_ec = -1;
    p0->f_f0 = 0;
    p0->f_100 = 0;
    sub_695140(q2, p0);
    char *q3 = (char *)p0 + 0x20;
    sub_6C7620(q3, p0);
    char *q4 = (char *)p0 + 0x38;
    sub_6C74D8(q4, p0);
}
