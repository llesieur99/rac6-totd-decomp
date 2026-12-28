/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 17 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00749364
 * Extent   : 0x00749364 .. 0x007494F8 (404 bytes, 101 instructions)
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
 * Slot     : 0x008AC0C4 (disc), the TOC entry it reads
 * Function : `sub_7484C8`, at 0x007484C8 (disc), its descriptor at 0x00883088
 * Function : `sub_748538`, at 0x00748538 (disc), its descriptor at 0x00883090
 * Function : `sub_748754`, at 0x00748754 (disc), its descriptor at 0x00883098
 * Function : `sub_7489A0`, at 0x007489A0 (disc), its descriptor at 0x008830A0
 * Function : `sub_748B18`, at 0x00748B18 (disc), its descriptor at 0x008830A8
 * Function : `sub_748C14`, at 0x00748C14 (disc), its descriptor at 0x008830B0
 * Function : `sub_748D14`, at 0x00748D14 (disc), its descriptor at 0x008830B8
 * Function : `sub_748DC4`, at 0x00748DC4 (disc), its descriptor at 0x008830C0
 * Function : `sub_748EA8`, at 0x00748EA8 (disc), its descriptor at 0x008830C8
 * Function : `sub_748F58`, at 0x00748F58 (disc), its descriptor at 0x008830D0
 * Function : `sub_74903C`, at 0x0074903C (disc), its descriptor at 0x008830D8
 * Function : `sub_7490EC`, at 0x007490EC (disc), its descriptor at 0x008830E0
 * Function : `sub_7491D0`, at 0x007491D0 (disc), its descriptor at 0x008830E8
 * Function : `sub_749280`, at 0x00749280 (disc), its descriptor at 0x008830F0
 * File TOC : 0x00857134 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x0085713C, 0x00857190, 0x00857194, 0x00857198,
 *            0x0085719C, 0x008571A0, 0x008571A4, 0x008571A8,
 *            0x008571AC, 0x008571B0, 0x008571B4, 0x008571B8,
 *            0x008571BC, 0x008571C0, 0x008571C4, 0x008571C8,
 *            0x008571CC, 0x008571D0, 0x008571D4, 0x008571D8,
 *            0x008571DC, 0x008571E0, 0x008571E4, 0x008571E8,
 *            0x008571EC, 0x008571F0 (disc),
 *            the 26 entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 404 bytes at
 *            0x00749364 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC0C4, the linked strings are the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_749364.c
 *     disc: match: 404 bytes at 0x749364, and its TOC entries at 0x8AC0C4,
 *       and its file's TOC entries at 0x85713C, 0x857190, 0x857194, 0x857198,
 *       0x85719C, 0x8571A0, 0x8571A4, 0x8571A8, 0x8571AC, 0x8571B0, 0x8571B4,
 *       0x8571B8, 0x8571BC, 0x8571C0, 0x8571C4, 0x8571C8, 0x8571CC, 0x8571D0,
 *       0x8571D4, 0x8571D8, 0x8571DC, 0x8571E0, 0x8571E4, 0x8571E8, 0x8571EC,
 *       0x8571F0,
 *       and its strings at 0x100067D8, 0x10012C10, 0x1001A3A8, 0x1002AEB0,
 *       0x1002CE68, 0x1002D168, 0x1002F5F8, 0x100385A0, 0x100385B0,
 *       0x10038600, 0x10038818, 0x10040C88
 *
 * What the code does
 * ------------------
 * It calls `sub_6A8AB0` and passes it its first argument. It then calls
 * `sub_6A8948` and passes it two arguments: its first argument and the
 * string `"CColor"`. It then calls `sub_6A8338` and passes it three
 * arguments: its first argument; 0; and 0. It then calls `sub_6A77C0` and
 * passes it two arguments: its first argument and 0. It then calls
 * `sub_6A8130` and passes it five arguments: its first argument; the
 * string `"Color"`; the string `"CColor"`; the string `""`; and the
 * address of the function `sub_7484C8`. It then calls `sub_6A77C0` and
 * passes it two arguments: its first argument and the string `"Color"`.
 * It then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"new"`; and the address of the function
 * `sub_748538`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"set"`; and the address of the function
 * `sub_748754`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"setColor"`; and the address of the
 * function `sub_7489A0`. It then calls `sub_6A7C30` and passes it three
 * arguments: its first argument; the string `"tostring"`; and the address
 * of the function `sub_748B18`. It then calls `sub_6A7C30` and passes it
 * three arguments: its first argument; the string `"copy"`; and the
 * address of the function `sub_748C14`. It then calls `sub_6A7A40` and
 * passes it four arguments: its first argument; the string `"r"`; the
 * address of the function `sub_748D14`; and the address of the function
 * `sub_748DC4`. It then calls `sub_6A7A40` and passes it four arguments:
 * its first argument; the string `"g"`; the address of the function
 * `sub_748EA8`; and the address of the function `sub_748F58`. It then
 * calls `sub_6A7A40` and passes it four arguments: its first argument;
 * the string `"b"`; the address of the function `sub_74903C`; and the
 * address of the function `sub_7490EC`. It then calls `sub_6A7A40` and
 * passes it four arguments: its first argument; the string `"a"`; the
 * address of the function `sub_7491D0`; and the address of the function
 * `sub_749280`. It then calls `sub_6A7798` and passes it its first
 * argument. It then calls `sub_6A7798` and passes it its first argument.
 * It returns 1.
 *
 * The extent
 * ----------
 * A frame and 17 calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3D98(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads 26 entries there, through the pointer, from -0x8000 on; the other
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
 * * The name.  `sub_749364` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_7484C8(void);
extern void sub_748538(void);
extern void sub_748754(void);
extern void sub_7489A0(void);
extern void sub_748B18(void);
extern void sub_748C14(void);
extern void sub_748D14(void);
extern void sub_748DC4(void);
extern void sub_748EA8(void);
extern void sub_748F58(void);
extern void sub_74903C(void);
extern void sub_7490EC(void);
extern void sub_7491D0(void);
extern void sub_749280(void);
extern void sub_6A7798(int);
extern void sub_6A77C0(int, char *);
extern void sub_6A7A40(int, char *, char *, char *);
extern void sub_6A7C30(int, char *, char *);
extern void sub_6A8130(int, char *, char *, char *, char *);
extern void sub_6A8338(int, int, int);
extern void sub_6A8948(int, char *);
extern void sub_6A8AB0(int);

int sub_749364(int p0)
{
    sub_6A8AB0(p0);
    sub_6A8948(p0, "CColor");
    sub_6A8338(p0, 0, 0);
    sub_6A77C0(p0, 0);
    sub_6A8130(p0, "Color", "CColor", "", sub_7484C8);
    sub_6A77C0(p0, "Color");
    sub_6A7C30(p0, "new", sub_748538);
    sub_6A7C30(p0, "set", sub_748754);
    sub_6A7C30(p0, "setColor", sub_7489A0);
    sub_6A7C30(p0, "tostring", sub_748B18);
    sub_6A7C30(p0, "copy", sub_748C14);
    sub_6A7A40(p0, "r", sub_748D14, sub_748DC4);
    sub_6A7A40(p0, "g", sub_748EA8, sub_748F58);
    sub_6A7A40(p0, "b", sub_74903C, sub_7490EC);
    sub_6A7A40(p0, "a", sub_7491D0, sub_749280);
    sub_6A7798(p0);
    sub_6A7798(p0);
    return 1;
}
