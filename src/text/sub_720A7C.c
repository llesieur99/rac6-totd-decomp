/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_73B9C0`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00720A7C
 * Extent   : 0x00720A7C .. 0x00720AA8 (44 bytes, 11 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_73B9C0`, at 0x0073B9C0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 44 bytes at
 *            0x00720A7C are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_720A7C.c
 *     disc: match: 44 bytes at 0x720A7C
 *
 * What the code does
 * ------------------
 * It calls `sub_73B9C0` and returns `r0`. It returns an
 * `unsigned long long`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_73B9C0`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The frame.  `-mminimal-toc` is the file's: the compiler keeps room in
 *   every frame for r30, the pointer to the file's own TOC, and r31,
 *   whether the function saves them or not, and this function's frame is
 *   16 bytes bigger than its saves need; the same source without it fails
 *   (docs/COMPILER.md, the minimal TOC).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_720A7C_s0`, `struct sub_720A7C_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_720A7C` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_720A7C_s0;
struct sub_720A7C_s1;
struct sub_720A7C_s0 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_720A7C_s1 {
    char pad_0[0xC];
    struct sub_720A7C_s0 *f_c;
};

extern unsigned long long sub_73B9C0(unsigned int, int);

unsigned long long sub_720A7C(struct sub_720A7C_s1 *p0, int p1)
{
    struct sub_720A7C_s0 *v0 = p0->f_c;
    unsigned long long r0 = sub_73B9C0(v0->f_14, p1);
    return r0;
}
