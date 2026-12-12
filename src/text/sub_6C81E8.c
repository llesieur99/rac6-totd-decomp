/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of six calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006C81E8
 * Extent   : 0x006C81E8 .. 0x006C8274 (140 bytes, 35 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668E50`, at 0x00668E50 (disc)
 * Callee   : `sub_669B08`, at 0x00669B08 (disc)
 * Callee   : `sub_66B738`, at 0x0066B738 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008AA8C8, 0x008AA8D0, 0x008AA928, 0x008AA92C (disc),
 *            the slots of the four TOC entries it reads
 * Function : `sub_6C88A8`, at 0x006C88A8 (disc), its descriptor at 0x0087FD58
 * Function : `sub_6C8998`, at 0x006C8998 (disc), its descriptor at 0x0087FD60
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 140 bytes at
 *            0x006C81E8 are reproduced, the linked TOC entries hold what
 *            the disc's hold at their slots and the linked strings are
 *            the disc's bytes at the addresses the entries hold.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6C81E8.c
 *     disc: match: 140 bytes at 0x6C81E8, and its TOC entries at 0x8AA8C8,
 *       0x8AA8D0, 0x8AA928, 0x8AA92C, and its strings at 0x1002BC50,
 *       0x1002BC58
 *
 * What the code does
 * ------------------
 * It calls `sub_66B738` and passes it two arguments: its first argument
 * and the string `"__index"`. It then calls `sub_668E50` and passes it
 * three arguments: its first argument; the address of the function
 * `sub_6C8998`; and 0. It then calls `sub_669B08` and passes it two
 * arguments: its first argument and -3. It then calls `sub_66B738` and
 * passes it two arguments: its first argument and the string
 * `"__newindex"`. It then calls `sub_668E50` and passes it three
 * arguments: its first argument; the address of the function
 * `sub_6C88A8`; and 0. It then calls `sub_669B08` and passes it two
 * arguments: its first argument and -3.
 *
 * The extent
 * ----------
 * A frame and six calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lwz r4,-0x5594(r2)`; they do not follow each other.  The compiler
 * writes a file's entries in the order of their first use, so other
 * functions of the game's file read the entries between them first.  The
 * base is the module descriptor's for this function - one of the disc's
 * three - and the gate checks it; each slot is the base plus a
 * displacement of the code, the `Slots` line.  The gate compiles the file
 * to the compiler's assembly, gives each entry (`.tc32`) a section of its
 * own, and links each at the slot of the `Slots` line that holds its
 * value on the disc, one slot each; the SDK's linker computes the
 * displacements from the base, which it takes 0x8000 past the start of
 * the output's `.got`.  The bytes of the entries are compared too: an
 * entry that holds the address of a function holds its descriptor's - in
 * C, the function's name - and the link places the name at the descriptor
 * the disc has for it, the `Function` line; the gate checks that this
 * descriptor's first word is the function's code and its second a TOC
 * base; an entry that holds the address of a string is relocated to the
 * literal of the source; the gate gives each literal (what a label of
 * `.rodata` opens) a section of its own too, the link places it at the
 * address the disc's entry at the slot holds, and the gate compares its
 * bytes with the disc's there.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The functions whose address the code takes.  Their types are not
 *   known: `void (void)` is written, and the address of a function is the
 *   same whatever its type.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_6C81E8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_6C88A8(void);
extern void sub_6C8998(void);
extern void sub_668E50(int, char *, int);
extern void sub_669B08(int, int);
extern void sub_66B738(int, char *);

void sub_6C81E8(int p0)
{
    sub_66B738(p0, "__index");
    sub_668E50(p0, sub_6C8998, 0);
    sub_669B08(p0, -3);
    sub_66B738(p0, "__newindex");
    sub_668E50(p0, sub_6C88A8, 0);
    sub_669B08(p0, -3);
}
