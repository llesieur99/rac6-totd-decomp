/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0071A5EC
 * Extent   : 0x0071A5EC .. 0x0071A65C (112 bytes, 28 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_714580`, at 0x00714580 (disc)
 * Callee   : `sub_71483C`, at 0x0071483C (disc)
 * Callee   : `sub_71AA2C`, at 0x0071AA2C (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008ABF40 (disc), the TOC entry it reads
 * Global   : `g_10136538`, at 0x10136538 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 112 bytes at
 *            0x0071A5EC are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008ABF40.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_71A5EC.c
 *     disc: match: 112 bytes at 0x71A5EC, and its TOC entries at 0x8ABF40
 *
 * What the code does
 * ------------------
 * It calls `sub_71483C` and `sub_71AA2C` and `sub_714580`, writes five
 * fields and returns `r2`. It returns an `unsigned long long`.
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
 * `lwz r0,-0x3F1C(r2)`.  The base is the module descriptor's for this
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
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_71A5EC_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_71A5EC` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_71A5EC_s0;
struct sub_71A5EC_s0 {
    unsigned int f_0;
    char pad_4[0x80];
    unsigned int f_84;
    unsigned int f_88;
    unsigned int f_8c;
    unsigned int f_90;
};

extern char g_10136538[];
extern unsigned long long sub_714580(char *);
extern void sub_71483C(char *, int);
extern void sub_71AA2C(char *);

unsigned long long sub_71A5EC(struct sub_71A5EC_s0 *p0, int p1)
{
    sub_71483C(p0, p1);
    char *q0 = (char *)p0 + 0x2C;
    p0->f_0 = g_10136538;
    sub_71AA2C(q0);
    unsigned long long r2 = sub_714580(p0);
    p0->f_84 = 0;
    p0->f_88 = 0;
    p0->f_8c = 0;
    p0->f_90 = -0x7EFEFFFF;
    return r2;
}
