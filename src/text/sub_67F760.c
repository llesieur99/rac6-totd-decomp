/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of five calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0067F760
 * Extent   : 0x0067F760 .. 0x0067F7E4 (132 bytes, 33 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668698`, at 0x00668698 (disc)
 * Callee   : `sub_668750`, at 0x00668750 (disc)
 * Callee   : `sub_668E50`, at 0x00668E50 (disc)
 * Callee   : `sub_66D728`, at 0x0066D728 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AA170 (disc), the first of the two TOC entries it reads
 * Function : `sub_682A58`, at 0x00682A58 (disc), its descriptor at 0x0087E370
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 132 bytes at
 *            0x0067F760 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008AA170.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_67F760.c
 *     disc: match: 132 bytes at 0x67F760, and its TOC entries at 0x8AA170
 *
 * What the code does
 * ------------------
 * It calls `sub_66D728` and passes it three arguments: its first
 * argument; 1; and 0. It then calls `sub_66D728` and passes it three
 * arguments: its first argument; 2; and 0. It then calls `sub_668698` and
 * passes it two arguments: its first argument and 2. It then calls
 * `sub_668750` and passes it two arguments: its first argument and the
 * float constant 0.0. It then calls `sub_668E50` and passes it three
 * arguments: its first argument; the address of the function
 * `sub_682A58`; and 3. It returns 1.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lfs f1,-0x5CE8(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds a constant is the
 * constant itself, so the literal of the source is checked bit for bit;
 * an entry that holds the address of a function holds its descriptor's -
 * in C, the function's name - and the link places the name at the
 * descriptor the disc has for it, the `Function` line; the gate checks
 * that this descriptor's first word is the function's code and its second
 * a TOC base.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_67F760` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_682A58(void);
extern void sub_668698(int, int);
extern void sub_668750(int, float);
extern void sub_668E50(int, char *, int);
extern void sub_66D728(int, int, int);

int sub_67F760(int p0)
{
    sub_66D728(p0, 1, 0);
    sub_66D728(p0, 2, 0);
    sub_668698(p0, 2);
    sub_668750(p0, 0.0f);
    sub_668E50(p0, sub_682A58, 3);
    return 1;
}
