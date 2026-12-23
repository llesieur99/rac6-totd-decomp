/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor with a loop and one test: it returns a value it reads or
 * computes.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007E7328
 * Extent   : 0x007E7328 .. 0x007E73A0 (120 bytes, 30 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC910 (disc), the TOC entry it reads
 * Global   : `g_10862170`, at 0x10862170 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 120 bytes at
 *            0x007E7328 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008AC910.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7E7328.c
 *     disc: match: 120 bytes at 0x7E7328, and its TOC entries at 0x8AC910
 *
 * What the code does
 * ------------------
 * It runs a round `0x20` times: each round, it tests again and moves its
 * variable on. It returns a `char *`.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes the head of a loop and a label only a branch reaches
 * (`.p2align 3`), the function's section takes that alignment, and its
 * size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r7,-0x354C(r2)`.  The base is the module descriptor's for this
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_7E7328_s0` stands for what a pointer points to: only the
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
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The name.  `sub_7E7328` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_7E7328_s0;
struct sub_7E7328_s0 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
};

extern char g_10862170[];

char *sub_7E7328(unsigned char p0)
{
    char *x3 = g_10862170;
    int i0;
    for (i0 = 0; i0 < 0x20; i0++) {
        struct sub_7E7328_s0 *v0 = *(struct sub_7E7328_s0 *const *)x3;
        if (v0 != 0
                && (((unsigned long long)(((v0->f_0 << 7) & 0xFFFF0000)
                | ((v0->f_4 >> 9) & 0xFFFF)) << 32)
                | ((unsigned long long)(((v0->f_8 << 7) & 0xFFFF0000)
                | ((v0->f_c >> 9) & 0xFFFF)) & 0xFFFFFFFFULL)) == p0) {
            return v0;
        }
        x3 += 0x28;
    }
    return 0;
}
