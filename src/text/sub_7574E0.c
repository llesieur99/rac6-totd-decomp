/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 35 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007574E0
 * Extent   : 0x007574E0 .. 0x007577D8 (760 bytes, 190 instructions)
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
 * Slot     : 0x008AC100 (disc), the TOC entry it reads
 * Function : `sub_7554C8`, at 0x007554C8 (disc), its descriptor at 0x00883718
 * Function : `sub_755538`, at 0x00755538 (disc), its descriptor at 0x00883720
 * Function : `sub_7556B0`, at 0x007556B0 (disc), its descriptor at 0x00883728
 * Function : `sub_755880`, at 0x00755880 (disc), its descriptor at 0x00883730
 * Function : `sub_7559F8`, at 0x007559F8 (disc), its descriptor at 0x00883738
 * Function : `sub_755B6C`, at 0x00755B6C (disc), its descriptor at 0x00883740
 * Function : `sub_755CE0`, at 0x00755CE0 (disc), its descriptor at 0x00883748
 * Function : `sub_755DD8`, at 0x00755DD8 (disc), its descriptor at 0x00883750
 * Function : `sub_755ED0`, at 0x00755ED0 (disc), its descriptor at 0x00883758
 * Function : `sub_756044`, at 0x00756044 (disc), its descriptor at 0x00883760
 * Function : `sub_7561BC`, at 0x007561BC (disc), its descriptor at 0x00883768
 * Function : `sub_7562BC`, at 0x007562BC (disc), its descriptor at 0x00883770
 * Function : `sub_756434`, at 0x00756434 (disc), its descriptor at 0x00883778
 * Function : `sub_7565AC`, at 0x007565AC (disc), its descriptor at 0x00883780
 * Function : `sub_756768`, at 0x00756768 (disc), its descriptor at 0x00883788
 * Function : `sub_756934`, at 0x00756934 (disc), its descriptor at 0x00883790
 * Function : `sub_756A30`, at 0x00756A30 (disc), its descriptor at 0x00883798
 * Function : `sub_756BA8`, at 0x00756BA8 (disc), its descriptor at 0x008837A0
 * Function : `sub_756D20`, at 0x00756D20 (disc), its descriptor at 0x008837A8
 * Function : `sub_756E64`, at 0x00756E64 (disc), its descriptor at 0x008837B0
 * Function : `sub_756FD8`, at 0x00756FD8 (disc), its descriptor at 0x008837B8
 * Function : `sub_7570D8`, at 0x007570D8 (disc), its descriptor at 0x008837C0
 * Function : `sub_757158`, at 0x00757158 (disc), its descriptor at 0x008837C8
 * Function : `sub_757230`, at 0x00757230 (disc), its descriptor at 0x008837D0
 * Function : `sub_7572B0`, at 0x007572B0 (disc), its descriptor at 0x008837D8
 * Function : `sub_757388`, at 0x00757388 (disc), its descriptor at 0x008837E0
 * Function : `sub_757408`, at 0x00757408 (disc), its descriptor at 0x008837E8
 * Function : `sub_7577D8`, at 0x007577D8 (disc), its descriptor at 0x008837F8
 * Function : `sub_7578B8`, at 0x007578B8 (disc), its descriptor at 0x00883800
 * Function : `sub_757A50`, at 0x00757A50 (disc), its descriptor at 0x00883808
 * File TOC : 0x00857B14 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x00857B1C, 0x00857BE0, 0x00857BE4, 0x00857BE8,
 *            0x00857BEC, 0x00857BF0, 0x00857BF4, 0x00857BF8,
 *            0x00857BFC, 0x00857C00, 0x00857C04, 0x00857C08,
 *            0x00857C0C, 0x00857C10, 0x00857C14, 0x00857C18,
 *            0x00857C1C, 0x00857C20, 0x00857C24, 0x00857C28,
 *            0x00857C2C, 0x00857C30, 0x00857C34, 0x00857C38,
 *            0x00857C3C, 0x00857C40, 0x00857C44, 0x00857C48,
 *            0x00857C4C, 0x00857C50, 0x00857C54, 0x00857C58,
 *            0x00857C5C, 0x00857C60, 0x00857C64, 0x00857C68,
 *            0x00857C6C, 0x00857C70, 0x00857C74, 0x00857C78,
 *            0x00857C7C, 0x00857C80, 0x00857C84, 0x00857C88,
 *            0x00857C8C, 0x00857C90, 0x00857C94, 0x00857C98,
 *            0x00857C9C, 0x00857CA0, 0x00857CA4, 0x00857CA8,
 *            0x00857CAC, 0x00857CB0, 0x00857CB4, 0x00857CB8,
 *            0x00857CBC, 0x00857CC0 (disc),
 *            the 58 entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 760 bytes at
 *            0x007574E0 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC100, the linked strings are the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7574E0.c
 *     disc: match: 760 bytes at 0x7574E0, and its TOC entries at 0x8AC100,
 *       and its file's TOC entries at 0x857B1C, 0x857BE0, 0x857BE4, 0x857BE8,
 *       0x857BEC, 0x857BF0, 0x857BF4, 0x857BF8, 0x857BFC, 0x857C00, 0x857C04,
 *       0x857C08, 0x857C0C, 0x857C10, 0x857C14, 0x857C18, 0x857C1C, 0x857C20,
 *       0x857C24, 0x857C28, 0x857C2C, 0x857C30, 0x857C34, 0x857C38, 0x857C3C,
 *       0x857C40, 0x857C44, 0x857C48, 0x857C4C, 0x857C50, 0x857C54, 0x857C58,
 *       0x857C5C, 0x857C60, 0x857C64, 0x857C68, 0x857C6C, 0x857C70, 0x857C74,
 *       0x857C78, 0x857C7C, 0x857C80, 0x857C84, 0x857C88, 0x857C8C, 0x857C90,
 *       0x857C94, 0x857C98, 0x857C9C, 0x857CA0, 0x857CA4, 0x857CA8, 0x857CAC,
 *       0x857CB0, 0x857CB4, 0x857CB8, 0x857CBC, 0x857CC0,
 *       and its strings at 0x10012C10, 0x1001F3B0, 0x10020730, 0x1002AEB0,
 *       0x1002C4E8, 0x1002C918, 0x1002CE68, 0x100385B0, 0x100393E0,
 *       0x100398A8, 0x1003A078, 0x1003AAC0, 0x1003AAC8, 0x1003AE08,
 *       0x1003AE18, 0x1003AE28, 0x1003AE38, 0x1003AE48, 0x1003AE50,
 *       0x1003AE58, 0x1003AE60, 0x1003AE70, 0x1003AE80, 0x1003AE90,
 *       0x1003AE98, 0x1003B2C0, 0x10040C88, 0x10049940
 *
 * What the code does
 * ------------------
 * It calls `sub_6A8AB0` and passes it its first argument. It then calls
 * `sub_6A8948` and passes it two arguments: its first argument and the
 * string `"CMatrix"`. It then calls `sub_6A8948` and passes it two
 * arguments: its first argument and the string `"CVector3"`. It then
 * calls `sub_6A8338` and passes it three arguments: its first argument;
 * 0; and 0. It then calls `sub_6A77C0` and passes it two arguments: its
 * first argument and 0. It then calls `sub_6A8130` and passes it five
 * arguments: its first argument; the string `"Vector"`; the string
 * `"CVector3"`; the string `""`; and the address of the function
 * `sub_7554C8`. It then calls `sub_6A77C0` and passes it two arguments:
 * its first argument and the string `"Vector"`. It then calls
 * `sub_6A7C30` and passes it three arguments: its first argument; the
 * string `"new"`; and the address of the function `sub_7577D8`. It then
 * calls `sub_6A7C30` and passes it three arguments: its first argument;
 * the string `"new"`; and the address of the function `sub_7578B8`. It
 * then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"new"`; and the address of the function
 * `sub_757A50`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `".eq"`; and the address of the function
 * `sub_755538`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"set"`; and the address of the function
 * `sub_7556B0`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"setVector"`; and the address of the
 * function `sub_755880`. It then calls `sub_6A7C30` and passes it three
 * arguments: its first argument; the string `"distanceSquared"`; and the
 * address of the function `sub_7559F8`. It then calls `sub_6A7C30` and
 * passes it three arguments: its first argument; the string `"distance"`;
 * and the address of the function `sub_755B6C`. It then calls
 * `sub_6A7C30` and passes it three arguments: its first argument; the
 * string `"lengthSquared"`; and the address of the function `sub_755CE0`.
 * It then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"length"`; and the address of the function
 * `sub_755DD8`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"dot"`; and the address of the function
 * `sub_755ED0`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"cross"`; and the address of the
 * function `sub_756044`. It then calls `sub_6A7C30` and passes it three
 * arguments: its first argument; the string `"normalize"`; and the
 * address of the function `sub_7561BC`. It then calls `sub_6A7C30` and
 * passes it three arguments: its first argument; the string
 * `"minVector"`; and the address of the function `sub_7562BC`. It then
 * calls `sub_6A7C30` and passes it three arguments: its first argument;
 * the string `"maxVector"`; and the address of the function `sub_756434`.
 * It then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"linear"`; and the address of the function
 * `sub_7565AC`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"transform"`; and the address of the
 * function `sub_756768`. It then calls `sub_6A7C30` and passes it three
 * arguments: its first argument; the string `"tostring"`; and the address
 * of the function `sub_756934`. It then calls `sub_6A7C30` and passes it
 * three arguments: its first argument; the string `"add"`; and the
 * address of the function `sub_756A30`. It then calls `sub_6A7C30` and
 * passes it three arguments: its first argument; the string `"subtract"`;
 * and the address of the function `sub_756BA8`. It then calls
 * `sub_6A7C30` and passes it three arguments: its first argument; the
 * string `"scale"`; and the address of the function `sub_756D20`. It then
 * calls `sub_6A7C30` and passes it three arguments: its first argument;
 * the string `"equals"`; and the address of the function `sub_756E64`. It
 * then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"copy"`; and the address of the function
 * `sub_756FD8`. It then calls `sub_6A7A40` and passes it four arguments:
 * its first argument; the string `"x"`; the address of the function
 * `sub_7570D8`; and the address of the function `sub_757158`. It then
 * calls `sub_6A7A40` and passes it four arguments: its first argument;
 * the string `"y"`; the address of the function `sub_757230`; and the
 * address of the function `sub_7572B0`. It then calls `sub_6A7A40` and
 * passes it four arguments: its first argument; the string `"z"`; the
 * address of the function `sub_757388`; and the address of the function
 * `sub_757408`. It then calls `sub_6A7798` and passes it its first
 * argument. It then calls `sub_6A7798` and passes it its first argument.
 * It returns 1.
 *
 * The extent
 * ----------
 * A frame and 35 calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3D5C(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads 58 entries there, through the pointer, from -0x8000 on; the other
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
 * * The name.  `sub_7574E0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_7554C8(void);
extern void sub_755538(void);
extern void sub_7556B0(void);
extern void sub_755880(void);
extern void sub_7559F8(void);
extern void sub_755B6C(void);
extern void sub_755CE0(void);
extern void sub_755DD8(void);
extern void sub_755ED0(void);
extern void sub_756044(void);
extern void sub_7561BC(void);
extern void sub_7562BC(void);
extern void sub_756434(void);
extern void sub_7565AC(void);
extern void sub_756768(void);
extern void sub_756934(void);
extern void sub_756A30(void);
extern void sub_756BA8(void);
extern void sub_756D20(void);
extern void sub_756E64(void);
extern void sub_756FD8(void);
extern void sub_7570D8(void);
extern void sub_757158(void);
extern void sub_757230(void);
extern void sub_7572B0(void);
extern void sub_757388(void);
extern void sub_757408(void);
extern void sub_7577D8(void);
extern void sub_7578B8(void);
extern void sub_757A50(void);
extern void sub_6A7798(int);
extern void sub_6A77C0(int, char *);
extern void sub_6A7A40(int, char *, char *, char *);
extern void sub_6A7C30(int, char *, char *);
extern void sub_6A8130(int, char *, char *, char *, char *);
extern void sub_6A8338(int, int, int);
extern void sub_6A8948(int, char *);
extern void sub_6A8AB0(int);

int sub_7574E0(int p0)
{
    sub_6A8AB0(p0);
    sub_6A8948(p0, "CMatrix");
    sub_6A8948(p0, "CVector3");
    sub_6A8338(p0, 0, 0);
    sub_6A77C0(p0, 0);
    sub_6A8130(p0, "Vector", "CVector3", "", sub_7554C8);
    sub_6A77C0(p0, "Vector");
    sub_6A7C30(p0, "new", sub_7577D8);
    sub_6A7C30(p0, "new", sub_7578B8);
    sub_6A7C30(p0, "new", sub_757A50);
    sub_6A7C30(p0, ".eq", sub_755538);
    sub_6A7C30(p0, "set", sub_7556B0);
    sub_6A7C30(p0, "setVector", sub_755880);
    sub_6A7C30(p0, "distanceSquared", sub_7559F8);
    sub_6A7C30(p0, "distance", sub_755B6C);
    sub_6A7C30(p0, "lengthSquared", sub_755CE0);
    sub_6A7C30(p0, "length", sub_755DD8);
    sub_6A7C30(p0, "dot", sub_755ED0);
    sub_6A7C30(p0, "cross", sub_756044);
    sub_6A7C30(p0, "normalize", sub_7561BC);
    sub_6A7C30(p0, "minVector", sub_7562BC);
    sub_6A7C30(p0, "maxVector", sub_756434);
    sub_6A7C30(p0, "linear", sub_7565AC);
    sub_6A7C30(p0, "transform", sub_756768);
    sub_6A7C30(p0, "tostring", sub_756934);
    sub_6A7C30(p0, "add", sub_756A30);
    sub_6A7C30(p0, "subtract", sub_756BA8);
    sub_6A7C30(p0, "scale", sub_756D20);
    sub_6A7C30(p0, "equals", sub_756E64);
    sub_6A7C30(p0, "copy", sub_756FD8);
    sub_6A7A40(p0, "x", sub_7570D8, sub_757158);
    sub_6A7A40(p0, "y", sub_757230, sub_7572B0);
    sub_6A7A40(p0, "z", sub_757388, sub_757408);
    sub_6A7798(p0);
    sub_6A7798(p0);
    return 1;
}
