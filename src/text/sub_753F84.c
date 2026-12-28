/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 18 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00753F84
 * Extent   : 0x00753F84 .. 0x0075411C (408 bytes, 102 instructions)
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
 * Slot     : 0x008AC0F8 (disc), the TOC entry it reads
 * Function : `sub_753890`, at 0x00753890 (disc), its descriptor at 0x00883640
 * Function : `sub_753928`, at 0x00753928 (disc), its descriptor at 0x00883648
 * Function : `sub_7539BC`, at 0x007539BC (disc), its descriptor at 0x00883650
 * Function : `sub_753AB8`, at 0x00753AB8 (disc), its descriptor at 0x00883658
 * Function : `sub_753B44`, at 0x00753B44 (disc), its descriptor at 0x00883660
 * Function : `sub_753BD8`, at 0x00753BD8 (disc), its descriptor at 0x00883668
 * Function : `sub_753CDC`, at 0x00753CDC (disc), its descriptor at 0x00883670
 * Function : `sub_753E30`, at 0x00753E30 (disc), its descriptor at 0x00883678
 * File TOC : 0x00857980 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x0085798C, 0x00857990, 0x008579A4, 0x008579B8,
 *            0x008579CC, 0x008579D0, 0x008579D4, 0x008579D8,
 *            0x008579DC, 0x008579E0, 0x008579E4, 0x008579E8,
 *            0x008579EC, 0x008579F0, 0x008579F4, 0x008579F8,
 *            0x008579FC, 0x00857A00, 0x00857A04, 0x00857A08,
 *            0x00857A0C (disc),
 *            the 21 entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 408 bytes at
 *            0x00753F84 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC0F8, the linked strings are the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_753F84.c
 *     disc: match: 408 bytes at 0x753F84, and its TOC entries at 0x8AC0F8,
 *       and its file's TOC entries at 0x85798C, 0x857990, 0x8579A4, 0x8579B8,
 *       0x8579CC, 0x8579D0, 0x8579D4, 0x8579D8, 0x8579DC, 0x8579E0, 0x8579E4,
 *       0x8579E8, 0x8579EC, 0x8579F0, 0x8579F4, 0x8579F8, 0x8579FC, 0x857A00,
 *       0x857A04, 0x857A08, 0x857A0C,
 *       and its strings at 0x1002AEB0, 0x1002C890, 0x1002CE68, 0x10037F50,
 *       0x10039B18, 0x1003A850, 0x1003A858, 0x1003A860, 0x1003A868,
 *       0x1003A878, 0x1003A880, 0x1003A908, 0x1003AA60
 *
 * What the code does
 * ------------------
 * It calls `sub_6A8AB0` and passes it its first argument. It then calls
 * `sub_6A8948` and passes it two arguments: its first argument and the
 * string `"CPresentation"`. It then calls `sub_6A8948` and passes it two
 * arguments: its first argument and the string `"CLuaObjectScene"`. It
 * then calls `sub_6A8948` and passes it two arguments: its first argument
 * and the string `"CLuaObjectElement"`. It then calls `sub_6A8948` and
 * passes it two arguments: its first argument and the string
 * `"CElement"`. It then calls `sub_6A8338` and passes it three arguments:
 * its first argument; 0; and 0. It then calls `sub_6A77C0` and passes it
 * two arguments: its first argument and 0. It then calls `sub_6A8130` and
 * passes it five arguments: its first argument; the string
 * `"Presentation"`; the string `"CPresentation"`; the string `""`; and
 * the address of the function `sub_753890`. It then calls `sub_6A77C0`
 * and passes it two arguments: its first argument and the string
 * `"Presentation"`. It then calls `sub_6A7A40` and passes it four
 * arguments: its first argument; the string `"root"`; the address of the
 * function `sub_753928`; and 0. It then calls `sub_6A7C30` and passes it
 * three arguments: its first argument; the string `"tostring"`; and the
 * address of the function `sub_7539BC`. It then calls `sub_6A7A40` and
 * passes it four arguments: its first argument; the string `"runTime"`;
 * the address of the function `sub_753AB8`; and 0. It then calls
 * `sub_6A7A40` and passes it four arguments: its first argument; the
 * string `"scene"`; the address of the function `sub_753B44`; and 0. It
 * then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"getScene"`; and the address of the function
 * `sub_753BD8`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"getByID"`; and the address of the
 * function `sub_753CDC`. It then calls `sub_6A7C30` and passes it three
 * arguments: its first argument; the string `"getById"`; and the address
 * of the function `sub_753E30`. It then calls `sub_6A7798` and passes it
 * its first argument. It then calls `sub_6A7798` and passes it its first
 * argument. It returns 1.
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
 * The function reads one entry of the TOC, with `lwz r30,-0x3D64(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads 21 entries there, through the pointer, from -0x8000 on; the other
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
 * * The name.  `sub_753F84` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_753890(void);
extern void sub_753928(void);
extern void sub_7539BC(void);
extern void sub_753AB8(void);
extern void sub_753B44(void);
extern void sub_753BD8(void);
extern void sub_753CDC(void);
extern void sub_753E30(void);
extern void sub_6A7798(int);
extern void sub_6A77C0(int, char *);
extern void sub_6A7A40(int, char *, char *, int);
extern void sub_6A7C30(int, char *, char *);
extern void sub_6A8130(int, char *, char *, char *, char *);
extern void sub_6A8338(int, int, int);
extern void sub_6A8948(int, char *);
extern void sub_6A8AB0(int);

int sub_753F84(int p0)
{
    sub_6A8AB0(p0);
    sub_6A8948(p0, "CPresentation");
    sub_6A8948(p0, "CLuaObjectScene");
    sub_6A8948(p0, "CLuaObjectElement");
    sub_6A8948(p0, "CElement");
    sub_6A8338(p0, 0, 0);
    sub_6A77C0(p0, 0);
    sub_6A8130(p0, "Presentation", "CPresentation", "", sub_753890);
    sub_6A77C0(p0, "Presentation");
    sub_6A7A40(p0, "root", sub_753928, 0);
    sub_6A7C30(p0, "tostring", sub_7539BC);
    sub_6A7A40(p0, "runTime", sub_753AB8, 0);
    sub_6A7A40(p0, "scene", sub_753B44, 0);
    sub_6A7C30(p0, "getScene", sub_753BD8);
    sub_6A7C30(p0, "getByID", sub_753CDC);
    sub_6A7C30(p0, "getById", sub_753E30);
    sub_6A7798(p0);
    sub_6A7798(p0);
    return 1;
}
