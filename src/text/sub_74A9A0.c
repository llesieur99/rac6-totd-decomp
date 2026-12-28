/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 17 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0074A9A0
 * Extent   : 0x0074A9A0 .. 0x0074AB2C (396 bytes, 99 instructions)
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
 * Slot     : 0x008AC0D0 (disc), the TOC entry it reads
 * Function : `sub_749F14`, at 0x00749F14 (disc), its descriptor at 0x00883148
 * Function : `sub_749FB4`, at 0x00749FB4 (disc), its descriptor at 0x00883150
 * Function : `sub_74A040`, at 0x0074A040 (disc), its descriptor at 0x00883158
 * Function : `sub_74A100`, at 0x0074A100 (disc), its descriptor at 0x00883160
 * Function : `sub_74A1FC`, at 0x0074A1FC (disc), its descriptor at 0x00883168
 * Function : `sub_74A374`, at 0x0074A374 (disc), its descriptor at 0x00883170
 * Function : `sub_74A494`, at 0x0074A494 (disc), its descriptor at 0x00883178
 * Function : `sub_74A5C4`, at 0x0074A5C4 (disc), its descriptor at 0x00883180
 * Function : `sub_74A738`, at 0x0074A738 (disc), its descriptor at 0x00883188
 * Function : `sub_74A858`, at 0x0074A858 (disc), its descriptor at 0x00883190
 * File TOC : 0x00857268 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x00857278, 0x008572B8, 0x008572BC, 0x008572C0,
 *            0x008572C4, 0x008572C8, 0x008572CC, 0x008572D0,
 *            0x008572D4, 0x008572D8, 0x008572DC, 0x008572E0,
 *            0x008572E4, 0x008572E8, 0x008572EC, 0x008572F0,
 *            0x008572F4, 0x008572F8, 0x008572FC, 0x00857300,
 *            0x00857304, 0x00857308 (disc),
 *            the 22 entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 396 bytes at
 *            0x0074A9A0 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC0D0, the linked strings are the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_74A9A0.c
 *     disc: match: 396 bytes at 0x74A9A0, and its TOC entries at 0x8AC0D0,
 *       and its file's TOC entries at 0x857278, 0x8572B8, 0x8572BC, 0x8572C0,
 *       0x8572C4, 0x8572C8, 0x8572CC, 0x8572D0, 0x8572D4, 0x8572D8, 0x8572DC,
 *       0x8572E0, 0x8572E4, 0x8572E8, 0x8572EC, 0x8572F0, 0x8572F4, 0x8572F8,
 *       0x8572FC, 0x857300, 0x857304, 0x857308,
 *       and its strings at 0x10003018, 0x10019CD0, 0x1002A238, 0x1002AEB0,
 *       0x1002C918, 0x1002C938, 0x1002C958, 0x1002CE68, 0x10037F50,
 *       0x100389F0, 0x100389F8, 0x10040C88
 *
 * What the code does
 * ------------------
 * It calls `sub_6A8AB0` and passes it its first argument. It then calls
 * `sub_6A8948` and passes it two arguments: its first argument and the
 * string `"CLuaObjectElement"`. It then calls `sub_6A8338` and passes it
 * three arguments: its first argument; 0; and 0. It then calls
 * `sub_6A77C0` and passes it two arguments: its first argument and 0. It
 * then calls `sub_6A8130` and passes it five arguments: its first
 * argument; the string `"Element"`; the string `"CLuaObjectElement"`; the
 * string `""`; and the address of the function `sub_749F14`. It then
 * calls `sub_6A77C0` and passes it two arguments: its first argument and
 * the string `"Element"`. It then calls `sub_6A7A40` and passes it four
 * arguments: its first argument; the string `"type"`; the address of the
 * function `sub_749FB4`; and 0. It then calls `sub_6A7A40` and passes it
 * four arguments: its first argument; the string `"id"`; the address of
 * the function `sub_74A040`; and 0. It then calls `sub_6A7C30` and passes
 * it three arguments: its first argument; the string `"tostring"`; and
 * the address of the function `sub_74A100`. It then calls `sub_6A7C30`
 * and passes it three arguments: its first argument; the string `".eq"`;
 * and the address of the function `sub_74A1FC`. It then calls
 * `sub_6A7C30` and passes it three arguments: its first argument; the
 * string `"get"`; and the address of the function `sub_74A374`. It then
 * calls `sub_6A7C30` and passes it three arguments: its first argument;
 * the string `"set"`; and the address of the function `sub_74A494`. It
 * then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"setAsType"`; and the address of the function
 * `sub_74A5C4`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"get_customproperty"`; and the address
 * of the function `sub_74A738`. It then calls `sub_6A7C30` and passes it
 * three arguments: its first argument; the string `"set_customproperty"`;
 * and the address of the function `sub_74A858`. It then calls
 * `sub_6A7798` and passes it its first argument. It then calls
 * `sub_6A7798` and passes it its first argument. It returns 1.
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
 * The function reads one entry of the TOC, with `lwz r30,-0x3D8C(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads 22 entries there, through the pointer, from -0x8000 on; the other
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
 * * The name.  `sub_74A9A0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_749F14(void);
extern void sub_749FB4(void);
extern void sub_74A040(void);
extern void sub_74A100(void);
extern void sub_74A1FC(void);
extern void sub_74A374(void);
extern void sub_74A494(void);
extern void sub_74A5C4(void);
extern void sub_74A738(void);
extern void sub_74A858(void);
extern void sub_6A7798(int);
extern void sub_6A77C0(int, char *);
extern void sub_6A7A40(int, char *, char *, int);
extern void sub_6A7C30(int, char *, char *);
extern void sub_6A8130(int, char *, char *, char *, char *);
extern void sub_6A8338(int, int, int);
extern void sub_6A8948(int, char *);
extern void sub_6A8AB0(int);

int sub_74A9A0(int p0)
{
    sub_6A8AB0(p0);
    sub_6A8948(p0, "CLuaObjectElement");
    sub_6A8338(p0, 0, 0);
    sub_6A77C0(p0, 0);
    sub_6A8130(p0, "Element", "CLuaObjectElement", "", sub_749F14);
    sub_6A77C0(p0, "Element");
    sub_6A7A40(p0, "type", sub_749FB4, 0);
    sub_6A7A40(p0, "id", sub_74A040, 0);
    sub_6A7C30(p0, "tostring", sub_74A100);
    sub_6A7C30(p0, ".eq", sub_74A1FC);
    sub_6A7C30(p0, "get", sub_74A374);
    sub_6A7C30(p0, "set", sub_74A494);
    sub_6A7C30(p0, "setAsType", sub_74A5C4);
    sub_6A7C30(p0, "get_customproperty", sub_74A738);
    sub_6A7C30(p0, "set_customproperty", sub_74A858);
    sub_6A7798(p0);
    sub_6A7798(p0);
    return 1;
}
