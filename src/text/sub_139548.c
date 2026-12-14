/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls `sub_13310`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00139548
 * Extent   : 0x00139548 .. 0x001395FC (180 bytes, 45 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008921A8 (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 180 bytes at
 *            0x00139548 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008921A8.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entry at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_139548.c
 *     disc: match: 180 bytes at 0x139548, and its TOC entries at 0x8921A8
 *
 * What the code does
 * ------------------
 * It calls `sub_13310`. It tests a condition: when it holds, it returns
 * `1`; otherwise it returns `0`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lfs f11,0x2270(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds a constant is the constant
 * itself, so the literal of the source is checked bit for bit.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_139548_s0`, `struct sub_139548_s1`,
 *   `struct sub_139548_s2`, `struct sub_139548_vec4` stand for what a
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
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_139548` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_139548_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_139548_s0;
struct sub_139548_s1;
struct sub_139548_s2;
struct sub_139548_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_139548_s1 {
    char pad_0[0x14];
    char *f_14;
};
struct sub_139548_s2 {
    char pad_0[0x10];
    struct sub_139548_s1 *f_10;
};

extern struct sub_139548_vec4 sub_13310(char *);

int sub_139548(struct sub_139548_s2 *p0)
{
    char *q0 = (char *)p0->f_10 + 0x258;
    struct sub_139548_vec4 r0 = sub_13310(q0);
    struct sub_139548_s0 *q1 =
        (struct sub_139548_s0 *)((p0->f_10)->f_14 + 0x30);
    if ((((r0.z - q1->f_8) * (r0.z - q1->f_8))
            + (((r0.x - q1->f_0) * (r0.x - q1->f_0))
                    + ((r0.y - q1->f_4) * (r0.y - q1->f_4)))) < 70.0f) {
        return 1;
    } else {
        return 0;
    }
}
