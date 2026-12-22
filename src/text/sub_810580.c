/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of eleven calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00810580
 * Extent   : 0x00810580 .. 0x00810650 (208 bytes, 52 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_810430`, at 0x00810430 (disc)
 * Callee   : `sub_810470`, at 0x00810470 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008ACD7C, 0x008ACD88, 0x008ACD8C, 0x008ACD90,
 *            0x008ACD94 (disc),
 *            the slots of the five TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 208 bytes at
 *            0x00810580 are reproduced, the linked TOC entries hold what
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_810580.c
 *     disc: match: 208 bytes at 0x810580, and its TOC entries at 0x8ACD7C,
 *       0x8ACD88, 0x8ACD8C, 0x8ACD90, 0x8ACD94, and its strings at 0x1003E958,
 *       0x10048670, 0x10048688, 0x10048698, 0x100486A8
 *
 * What the code does
 * ------------------
 * It calls `sub_810470` and passes it the string `"LuaAssertException"`.
 * It then calls `sub_810470` and passes it the string `"\n"`. It then
 * calls `sub_810470` and passes it the string `"Error in: "`. It then
 * calls `sub_810470` and passes it its second argument. It then calls
 * `sub_810470` and passes it the string `"\n"`. It then calls
 * `sub_810470` and passes it the string `"on line: "`. It then calls
 * `sub_810430` and passes it its third argument. It then calls
 * `sub_810470` and passes it the string `"\n"`. It then calls
 * `sub_810470` and passes it the string `"Condition: "`. It then calls
 * `sub_810470` and passes it its first argument. It then calls
 * `sub_810470` and passes it the string `"\n"`.
 *
 * The extent
 * ----------
 * A frame and eleven calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads five entries of the TOC, the first time with
 * `lwz r3,-0x30D4(r2)`; they do not follow each other.  The compiler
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
 * entry that holds the address of a string is relocated to the literal of
 * the source; the gate gives each literal (what a label of `.rodata`
 * opens) a section of its own too, the link places it at the address the
 * disc's entry at the slot holds, and the gate compares its bytes with
 * the disc's there.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The arguments of `sub_810470`.  The code hands it one, more than the
 *   none its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r3` before the call, and
 *   the compiler keeps no value nothing uses.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_810580` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_810430(int);
extern void sub_810470(char *);

void sub_810580(int p0, int p1, int p2)
{
    sub_810470("LuaAssertException");
    sub_810470("\n");
    sub_810470("Error in: ");
    sub_810470(p1);
    sub_810470("\n");
    sub_810470("on line: ");
    sub_810430((int)p2);
    sub_810470("\n");
    sub_810470("Condition: ");
    sub_810470(p0);
    sub_810470("\n");
}
