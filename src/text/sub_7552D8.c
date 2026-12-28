/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 22 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007552D8
 * Extent   : 0x007552D8 .. 0x007554C8 (496 bytes, 124 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6A7798`, at 0x006A7798 (disc)
 * Callee   : `sub_6A77C0`, at 0x006A77C0 (disc)
 * Callee   : `sub_6A7A40`, at 0x006A7A40 (disc)
 * Callee   : `sub_6A7C30`, at 0x006A7C30 (disc)
 * Callee   : `sub_6A8130`, at 0x006A8130 (disc)
 * Callee   : `sub_6A8338`, at 0x006A8338 (disc)
 * Callee   : `sub_6A8948`, at 0x006A8948 (disc)
 * Callee   : `sub_6A8AB0`, at 0x006A8AB0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC0FC (disc), the TOC entry it reads
 * Function : `sub_75411C`, at 0x0075411C (disc), its descriptor at 0x00883688
 * Function : `sub_75418C`, at 0x0075418C (disc), its descriptor at 0x00883690
 * Function : `sub_75426C`, at 0x0075426C (disc), its descriptor at 0x00883698
 * Function : `sub_75443C`, at 0x0075443C (disc), its descriptor at 0x008836A0
 * Function : `sub_7545B4`, at 0x007545B4 (disc), its descriptor at 0x008836A8
 * Function : `sub_75472C`, at 0x0075472C (disc), its descriptor at 0x008836B0
 * Function : `sub_754828`, at 0x00754828 (disc), its descriptor at 0x008836B8
 * Function : `sub_7549A0`, at 0x007549A0 (disc), its descriptor at 0x008836C0
 * Function : `sub_754B18`, at 0x00754B18 (disc), its descriptor at 0x008836C8
 * Function : `sub_754C5C`, at 0x00754C5C (disc), its descriptor at 0x008836D0
 * Function : `sub_754DD0`, at 0x00754DD0 (disc), its descriptor at 0x008836D8
 * Function : `sub_754ED0`, at 0x00754ED0 (disc), its descriptor at 0x008836E0
 * Function : `sub_754F50`, at 0x00754F50 (disc), its descriptor at 0x008836E8
 * Function : `sub_755028`, at 0x00755028 (disc), its descriptor at 0x008836F0
 * Function : `sub_7550A8`, at 0x007550A8 (disc), its descriptor at 0x008836F8
 * Function : `sub_755180`, at 0x00755180 (disc), its descriptor at 0x00883700
 * Function : `sub_755200`, at 0x00755200 (disc), its descriptor at 0x00883708
 * File TOC : 0x00857A10 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x00857A18, 0x00857A90, 0x00857A94, 0x00857A98,
 *            0x00857A9C, 0x00857AA0, 0x00857AA4, 0x00857AA8,
 *            0x00857AAC, 0x00857AB0, 0x00857AB4, 0x00857AB8,
 *            0x00857ABC, 0x00857AC0, 0x00857AC4, 0x00857AC8,
 *            0x00857ACC, 0x00857AD0, 0x00857AD4, 0x00857AD8,
 *            0x00857ADC, 0x00857AE0, 0x00857AE4, 0x00857AE8,
 *            0x00857AEC, 0x00857AF0, 0x00857AF4, 0x00857AF8,
 *            0x00857AFC, 0x00857B00, 0x00857B04, 0x00857B08,
 *            0x00857B0C, 0x00857B10 (disc),
 *            the 34 entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 496 bytes at
 *            0x007552D8 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC0FC, the linked strings are the
 *            disc's bytes at the addresses the entries hold and the
 *            linked entries of the file's TOC hold what the disc's hold
 *            at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7552D8.c
 *     disc: match: 496 bytes at 0x7552D8, and its TOC entries at 0x8AC0FC,
 *       and its file's TOC entries at 0x857A18, 0x857A90, 0x857A94, 0x857A98,
 *       0x857A9C, 0x857AA0, 0x857AA4, 0x857AA8, 0x857AAC, 0x857AB0, 0x857AB4,
 *       0x857AB8, 0x857ABC, 0x857AC0, 0x857AC4, 0x857AC8, 0x857ACC, 0x857AD0,
 *       0x857AD4, 0x857AD8, 0x857ADC, 0x857AE0, 0x857AE4, 0x857AE8, 0x857AEC,
 *       0x857AF0, 0x857AF4, 0x857AF8, 0x857AFC, 0x857B00, 0x857B04, 0x857B08,
 *       0x857B0C, 0x857B10,
 *       and its strings at 0x10012C10, 0x1001F3B0, 0x10020730, 0x1002AEB0,
 *       0x1002C4E8, 0x1002CE68, 0x100385B0, 0x100393E0, 0x10039788,
 *       0x1003A078, 0x1003AAA8, 0x1003AAB8, 0x1003AAC0, 0x1003AAC8,
 *       0x1003AD80, 0x10040C88, 0x10049940
 *
 * What the code does
 * ------------------
 * It calls `sub_6A8AB0` and passes it its first argument. It then calls
 * `sub_6A8948` and passes it two arguments: its first argument and the
 * string `"CRotation"`. It then calls `sub_6A8948` and passes it two
 * arguments: its first argument and the string `"CVector3"`. It then
 * calls `sub_6A8338` and passes it three arguments: its first argument;
 * 0; and 0. It then calls `sub_6A77C0` and passes it two arguments: its
 * first argument and 0. It then calls `sub_6A8130` and passes it five
 * arguments: its first argument; the string `"Rotation"`; the string
 * `"CRotation"`; the string `""`; and the address of the function
 * `sub_75411C`. It then calls `sub_6A77C0` and passes it two arguments:
 * its first argument and the string `"Rotation"`. It then calls
 * `sub_6A7C30` and passes it three arguments: its first argument; the
 * string `"new"`; and the address of the function `sub_75418C`. It then
 * calls `sub_6A7C30` and passes it three arguments: its first argument;
 * the string `"set"`; and the address of the function `sub_75426C`. It
 * then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"setRotation"`; and the address of the function
 * `sub_75443C`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"lookAt"`; and the address of the
 * function `sub_7545B4`. It then calls `sub_6A7C30` and passes it three
 * arguments: its first argument; the string `"tostring"`; and the address
 * of the function `sub_75472C`. It then calls `sub_6A7C30` and passes it
 * three arguments: its first argument; the string `"add"`; and the
 * address of the function `sub_754828`. It then calls `sub_6A7C30` and
 * passes it three arguments: its first argument; the string `"subtract"`;
 * and the address of the function `sub_7549A0`. It then calls
 * `sub_6A7C30` and passes it three arguments: its first argument; the
 * string `"scale"`; and the address of the function `sub_754B18`. It then
 * calls `sub_6A7C30` and passes it three arguments: its first argument;
 * the string `"equals"`; and the address of the function `sub_754C5C`. It
 * then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"copy"`; and the address of the function
 * `sub_754DD0`. It then calls `sub_6A7A40` and passes it four arguments:
 * its first argument; the string `"x"`; the address of the function
 * `sub_754ED0`; and the address of the function `sub_754F50`. It then
 * calls `sub_6A7A40` and passes it four arguments: its first argument;
 * the string `"y"`; the address of the function `sub_755028`; and the
 * address of the function `sub_7550A8`. It then calls `sub_6A7A40` and
 * passes it four arguments: its first argument; the string `"z"`; the
 * address of the function `sub_755180`; and the address of the function
 * `sub_755200`. It then calls `sub_6A7798` and passes it its first
 * argument. It then calls `sub_6A7798` and passes it its first argument.
 * It returns 1.
 *
 * The extent
 * ----------
 * A frame and 22 calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3D60(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads 34 entries there, through the pointer, from -0x8000 on; the other
 * functions of the game's file read the ones before.  The gate lays each
 * entry the compiler writes, in the compiler's assembly, at the slot of
 * the `File slots` line that holds its value on the disc, one slot each,
 * and the assembler computes the displacements.  The bytes of the entries
 * are compared too: the pointer is the disc's, and an entry that holds
 * the address of a string is relocated to the literal of the source,
 * which the link places at the address the disc's entry holds, and the
 * gate compares its bytes with the disc's there.
 *
 * What is still a hypothesis
 * --------------------------
 * * The level.  Only `-O1` gives these bytes: the same source at `-O2`
 *   fails (docs/COMPILER.md, the optimisation level is a property of the
 *   file).
 * * The TOC.  `-mminimal-toc` is the file's: the code reads its entries
 *   through a pointer to the file's own TOC, which only that option
 *   writes, and the same source without it fails (docs/COMPILER.md, the
 *   minimal TOC).  The gate lays the entries it reads at their slots;
 *   what the other functions of the game's file read is not reproduced
 *   here.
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
 * * The name.  `sub_7552D8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_75411C(void);
extern void sub_75418C(void);
extern void sub_75426C(void);
extern void sub_75443C(void);
extern void sub_7545B4(void);
extern void sub_75472C(void);
extern void sub_754828(void);
extern void sub_7549A0(void);
extern void sub_754B18(void);
extern void sub_754C5C(void);
extern void sub_754DD0(void);
extern void sub_754ED0(void);
extern void sub_754F50(void);
extern void sub_755028(void);
extern void sub_7550A8(void);
extern void sub_755180(void);
extern void sub_755200(void);
extern void sub_6A7798(int);
extern void sub_6A77C0(int, char *);
extern void sub_6A7A40(int, char *, char *, char *);
extern void sub_6A7C30(int, char *, char *);
extern void sub_6A8130(int, char *, char *, char *, char *);
extern void sub_6A8338(int, int, int);
extern void sub_6A8948(int, char *);
extern void sub_6A8AB0(int);

int sub_7552D8(int p0)
{
    sub_6A8AB0(p0);
    sub_6A8948(p0, "CRotation");
    sub_6A8948(p0, "CVector3");
    sub_6A8338(p0, 0, 0);
    sub_6A77C0(p0, 0);
    sub_6A8130(p0, "Rotation", "CRotation", "", sub_75411C);
    sub_6A77C0(p0, "Rotation");
    sub_6A7C30(p0, "new", sub_75418C);
    sub_6A7C30(p0, "set", sub_75426C);
    sub_6A7C30(p0, "setRotation", sub_75443C);
    sub_6A7C30(p0, "lookAt", sub_7545B4);
    sub_6A7C30(p0, "tostring", sub_75472C);
    sub_6A7C30(p0, "add", sub_754828);
    sub_6A7C30(p0, "subtract", sub_7549A0);
    sub_6A7C30(p0, "scale", sub_754B18);
    sub_6A7C30(p0, "equals", sub_754C5C);
    sub_6A7C30(p0, "copy", sub_754DD0);
    sub_6A7A40(p0, "x", sub_754ED0, sub_754F50);
    sub_6A7A40(p0, "y", sub_755028, sub_7550A8);
    sub_6A7A40(p0, "z", sub_755180, sub_755200);
    sub_6A7798(p0);
    sub_6A7798(p0);
    return 1;
}
