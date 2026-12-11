/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a loop: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006949D0
 * Extent   : 0x006949D0 .. 0x00694A38 (104 bytes, 26 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5A7108`, at 0x005A7108 (disc)
 * Callee   : `sub_694DF8`, at 0x00694DF8 (disc)
 * Callee   : `sub_839CAC`, at 0x00839CAC (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AA430 (disc), the TOC entry it reads
 * Global   : `g_10731400`, at 0x10731400 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 104 bytes at
 *            0x006949D0 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008AA430.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6949D0.c
 *     disc: match: 104 bytes at 0x6949D0, and its TOC entries at 0x8AA430
 *
 * What the code does
 * ------------------
 * It runs rounds while `*(const unsigned int *)(x16 + 0xE0) != 1` holds:
 * each round, it calls `sub_694DF8` and `sub_839CAC` and `sub_5A7108` and
 * moves its variable on. It returns a `char *`.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_839CAC` is not a function of the game but the import
 * stub of a system library's function: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r31,-0x5A2C(r2)`.  The base is the module descriptor's for this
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6949D0_s0`, `struct sub_6949D0_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_6949D0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6949D0_s0;
struct sub_6949D0_s1;
struct sub_6949D0_s0 {
    struct sub_6949D0_s1 *f_0;
};
struct sub_6949D0_s1 {
    char pad_0[0xE0];
    unsigned int f_e0;
};

extern struct sub_6949D0_s0 g_10731400[];
extern int sub_5A7108(int);
extern void sub_694DF8(void);
extern void sub_839CAC(void);

char *sub_6949D0(float f0)
{
    struct sub_6949D0_s1 *v0 = g_10731400->f_0;
    char *x16 = v0;
    while (*(const unsigned int *)(x16 + 0xE0) != 1) {
        sub_694DF8();
        sub_839CAC();
        int r2 = sub_5A7108(0x64);
        struct sub_6949D0_s1 *v1 = g_10731400->f_0;
        x16 = v1;
    }
    return x16;
}
