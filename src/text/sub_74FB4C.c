/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 18 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0074FB4C
 * Extent   : 0x0074FB4C .. 0x0074FD08 (444 bytes, 111 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6A7798`, at 0x006A7798 (disc)
 * Callee   : `sub_6A77C0`, at 0x006A77C0 (disc)
 * Callee   : `sub_6A7A40`, at 0x006A7A40 (disc)
 * Callee   : `sub_6A8130`, at 0x006A8130 (disc)
 * Callee   : `sub_6A8338`, at 0x006A8338 (disc)
 * Callee   : `sub_6A8948`, at 0x006A8948 (disc)
 * Callee   : `sub_6A8AB0`, at 0x006A8AB0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC0E8 (disc), the TOC entry it reads
 * Function : `sub_74EF24`, at 0x0074EF24 (disc), its descriptor at 0x008833D0
 * Function : `sub_74EFC4`, at 0x0074EFC4 (disc), its descriptor at 0x008833D8
 * Function : `sub_74F050`, at 0x0074F050 (disc), its descriptor at 0x008833E0
 * Function : `sub_74F128`, at 0x0074F128 (disc), its descriptor at 0x008833E8
 * Function : `sub_74F1B0`, at 0x0074F1B0 (disc), its descriptor at 0x008833F0
 * Function : `sub_74F284`, at 0x0074F284 (disc), its descriptor at 0x008833F8
 * Function : `sub_74F30C`, at 0x0074F30C (disc), its descriptor at 0x00883400
 * Function : `sub_74F3E0`, at 0x0074F3E0 (disc), its descriptor at 0x00883408
 * Function : `sub_74F468`, at 0x0074F468 (disc), its descriptor at 0x00883410
 * Function : `sub_74F53C`, at 0x0074F53C (disc), its descriptor at 0x00883418
 * Function : `sub_74F5C4`, at 0x0074F5C4 (disc), its descriptor at 0x00883420
 * Function : `sub_74F698`, at 0x0074F698 (disc), its descriptor at 0x00883428
 * Function : `sub_74F758`, at 0x0074F758 (disc), its descriptor at 0x00883430
 * Function : `sub_74F83C`, at 0x0074F83C (disc), its descriptor at 0x00883438
 * Function : `sub_74F8FC`, at 0x0074F8FC (disc), its descriptor at 0x00883440
 * Function : `sub_74F9E0`, at 0x0074F9E0 (disc), its descriptor at 0x00883448
 * Function : `sub_74FA70`, at 0x0074FA70 (disc), its descriptor at 0x00883450
 * File TOC : 0x00857628 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x0085765C, 0x00857660, 0x00857664, 0x00857668,
 *            0x0085766C, 0x00857670, 0x00857674, 0x00857678,
 *            0x0085767C, 0x00857680, 0x00857684, 0x00857688,
 *            0x0085768C, 0x00857690, 0x00857694, 0x00857698,
 *            0x0085769C, 0x008576A0, 0x008576A4, 0x008576A8,
 *            0x008576AC, 0x008576B0, 0x008576B4, 0x008576B8,
 *            0x008576BC, 0x008576C0, 0x008576C4, 0x008576C8,
 *            0x008576CC (disc),
 *            the 29 entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 444 bytes at
 *            0x0074FB4C are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC0E8, the linked strings are the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_74FB4C.c
 *     disc: match: 444 bytes at 0x74FB4C, and its TOC entries at 0x8AC0E8,
 *       and its file's TOC entries at 0x85765C, 0x857660, 0x857664, 0x857668,
 *       0x85766C, 0x857670, 0x857674, 0x857678, 0x85767C, 0x857680, 0x857684,
 *       0x857688, 0x85768C, 0x857690, 0x857694, 0x857698, 0x85769C, 0x8576A0,
 *       0x8576A4, 0x8576A8, 0x8576AC, 0x8576B0, 0x8576B4, 0x8576B8, 0x8576BC,
 *       0x8576C0, 0x8576C4, 0x8576C8, 0x8576CC,
 *       and its strings at 0x1002A068, 0x1002A658, 0x10038600, 0x10039D50,
 *       0x10039D58, 0x10039D68, 0x10039D78, 0x10039D88, 0x10039D98,
 *       0x10039DA8, 0x10039DB8, 0x10039DC8
 *
 * What the code does
 * ------------------
 * It calls `sub_6A8AB0` and passes it its first argument. It then calls
 * `sub_6A8948` and passes it two arguments: its first argument and the
 * string `"CLuaObjectNode"`. It then calls `sub_6A8948` and passes it two
 * arguments: its first argument and the string `"CLuaObjectText"`. It
 * then calls `sub_6A8948` and passes it two arguments: its first argument
 * and the string `"CColor"`. It then calls `sub_6A8338` and passes it
 * three arguments: its first argument; 0; and 0. It then calls
 * `sub_6A77C0` and passes it two arguments: its first argument and 0. It
 * then calls `sub_6A8130` and passes it five arguments: its first
 * argument; the string `"Text"`; the string `"CLuaObjectText"`; the
 * string `"CLuaObjectNode"`; and the address of the function
 * `sub_74EF24`. It then calls `sub_6A77C0` and passes it two arguments:
 * its first argument and the string `"Text"`. It then calls `sub_6A7A40`
 * and passes it four arguments: its first argument; the string
 * `"textString"`; the address of the function `sub_74EFC4`; and the
 * address of the function `sub_74F050`. It then calls `sub_6A7A40` and
 * passes it four arguments: its first argument; the string
 * `"horzScroll"`; the address of the function `sub_74F128`; and the
 * address of the function `sub_74F1B0`. It then calls `sub_6A7A40` and
 * passes it four arguments: its first argument; the string
 * `"vertScroll"`; the address of the function `sub_74F284`; and the
 * address of the function `sub_74F30C`. It then calls `sub_6A7A40` and
 * passes it four arguments: its first argument; the string `"boxWidth"`;
 * the address of the function `sub_74F3E0`; and the address of the
 * function `sub_74F468`. It then calls `sub_6A7A40` and passes it four
 * arguments: its first argument; the string `"boxHeight"`; the address of
 * the function `sub_74F53C`; and the address of the function
 * `sub_74F5C4`. It then calls `sub_6A7A40` and passes it four arguments:
 * its first argument; the string `"renderStyle"`; the address of the
 * function `sub_74F698`; and the address of the function `sub_74F758`. It
 * then calls `sub_6A7A40` and passes it four arguments: its first
 * argument; the string `"textType"`; the address of the function
 * `sub_74F83C`; and the address of the function `sub_74F8FC`. It then
 * calls `sub_6A7A40` and passes it four arguments: its first argument;
 * the string `"textColor"`; the address of the function `sub_74F9E0`; and
 * the address of the function `sub_74FA70`. It then calls `sub_6A7798`
 * and passes it its first argument. It then calls `sub_6A7798` and passes
 * it its first argument. It returns 1.
 *
 * The extent
 * ----------
 * A frame and 18 calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3D74(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads 29 entries there, through the pointer, from -0x8000 on; the other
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
 * * The name.  `sub_74FB4C` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_74EF24(void);
extern void sub_74EFC4(void);
extern void sub_74F050(void);
extern void sub_74F128(void);
extern void sub_74F1B0(void);
extern void sub_74F284(void);
extern void sub_74F30C(void);
extern void sub_74F3E0(void);
extern void sub_74F468(void);
extern void sub_74F53C(void);
extern void sub_74F5C4(void);
extern void sub_74F698(void);
extern void sub_74F758(void);
extern void sub_74F83C(void);
extern void sub_74F8FC(void);
extern void sub_74F9E0(void);
extern void sub_74FA70(void);
extern void sub_6A7798(int);
extern void sub_6A77C0(int, char *);
extern void sub_6A7A40(int, char *, char *, char *);
extern void sub_6A8130(int, char *, char *, char *, char *);
extern void sub_6A8338(int, int, int);
extern void sub_6A8948(int, char *);
extern void sub_6A8AB0(int);

int sub_74FB4C(int p0)
{
    sub_6A8AB0(p0);
    sub_6A8948(p0, "CLuaObjectNode");
    sub_6A8948(p0, "CLuaObjectText");
    sub_6A8948(p0, "CColor");
    sub_6A8338(p0, 0, 0);
    sub_6A77C0(p0, 0);
    sub_6A8130(p0, "Text", "CLuaObjectText", "CLuaObjectNode", sub_74EF24);
    sub_6A77C0(p0, "Text");
    sub_6A7A40(p0, "textString", sub_74EFC4, sub_74F050);
    sub_6A7A40(p0, "horzScroll", sub_74F128, sub_74F1B0);
    sub_6A7A40(p0, "vertScroll", sub_74F284, sub_74F30C);
    sub_6A7A40(p0, "boxWidth", sub_74F3E0, sub_74F468);
    sub_6A7A40(p0, "boxHeight", sub_74F53C, sub_74F5C4);
    sub_6A7A40(p0, "renderStyle", sub_74F698, sub_74F758);
    sub_6A7A40(p0, "textType", sub_74F83C, sub_74F8FC);
    sub_6A7A40(p0, "textColor", sub_74F9E0, sub_74FA70);
    sub_6A7798(p0);
    sub_6A7798(p0);
    return 1;
}
