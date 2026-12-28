/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 20 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0074BFF0
 * Extent   : 0x0074BFF0 .. 0x0074C1DC (492 bytes, 123 instructions)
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
 * Slot     : 0x008AC0D8 (disc), the TOC entry it reads
 * Function : `sub_74B054`, at 0x0074B054 (disc), its descriptor at 0x008831D0
 * Function : `sub_74B0F4`, at 0x0074B0F4 (disc), its descriptor at 0x008831D8
 * Function : `sub_74B180`, at 0x0074B180 (disc), its descriptor at 0x008831E0
 * Function : `sub_74B264`, at 0x0074B264 (disc), its descriptor at 0x008831E8
 * Function : `sub_74B2EC`, at 0x0074B2EC (disc), its descriptor at 0x008831F0
 * Function : `sub_74B3C0`, at 0x0074B3C0 (disc), its descriptor at 0x008831F8
 * Function : `sub_74B448`, at 0x0074B448 (disc), its descriptor at 0x00883200
 * Function : `sub_74B51C`, at 0x0074B51C (disc), its descriptor at 0x00883208
 * Function : `sub_74B5DC`, at 0x0074B5DC (disc), its descriptor at 0x00883210
 * Function : `sub_74B6C0`, at 0x0074B6C0 (disc), its descriptor at 0x00883218
 * Function : `sub_74B780`, at 0x0074B780 (disc), its descriptor at 0x00883220
 * Function : `sub_74B864`, at 0x0074B864 (disc), its descriptor at 0x00883228
 * Function : `sub_74B924`, at 0x0074B924 (disc), its descriptor at 0x00883230
 * Function : `sub_74BA08`, at 0x0074BA08 (disc), its descriptor at 0x00883238
 * Function : `sub_74BAC8`, at 0x0074BAC8 (disc), its descriptor at 0x00883240
 * Function : `sub_74BBAC`, at 0x0074BBAC (disc), its descriptor at 0x00883248
 * Function : `sub_74BC3C`, at 0x0074BC3C (disc), its descriptor at 0x00883250
 * Function : `sub_74BD18`, at 0x0074BD18 (disc), its descriptor at 0x00883258
 * Function : `sub_74BDA8`, at 0x0074BDA8 (disc), its descriptor at 0x00883260
 * Function : `sub_74BE84`, at 0x0074BE84 (disc), its descriptor at 0x00883268
 * Function : `sub_74BF14`, at 0x0074BF14 (disc), its descriptor at 0x00883270
 * File TOC : 0x00857354 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x00857388, 0x00857394, 0x00857398, 0x0085739C,
 *            0x008573A0, 0x008573A4, 0x008573A8, 0x008573AC,
 *            0x008573B0, 0x008573B4, 0x008573B8, 0x008573BC,
 *            0x008573C0, 0x008573C4, 0x008573C8, 0x008573CC,
 *            0x008573D0, 0x008573D4, 0x008573D8, 0x008573DC,
 *            0x008573E0, 0x008573E4, 0x008573E8, 0x008573EC,
 *            0x008573F0, 0x008573F4, 0x008573F8, 0x008573FC,
 *            0x00857400, 0x00857404, 0x00857408, 0x0085740C,
 *            0x00857410, 0x00857414, 0x00857418 (disc),
 *            the 35 entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 492 bytes at
 *            0x0074BFF0 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC0D8, the linked strings are the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_74BFF0.c
 *     disc: match: 492 bytes at 0x74BFF0, and its TOC entries at 0x8AC0D8,
 *       and its file's TOC entries at 0x857388, 0x857394, 0x857398, 0x85739C,
 *       0x8573A0, 0x8573A4, 0x8573A8, 0x8573AC, 0x8573B0, 0x8573B4, 0x8573B8,
 *       0x8573BC, 0x8573C0, 0x8573C4, 0x8573C8, 0x8573CC, 0x8573D0, 0x8573D4,
 *       0x8573D8, 0x8573DC, 0x8573E0, 0x8573E4, 0x8573E8, 0x8573EC, 0x8573F0,
 *       0x8573F4, 0x8573F8, 0x8573FC, 0x857400, 0x857404, 0x857408, 0x85740C,
 *       0x857410, 0x857414, 0x857418,
 *       and its strings at 0x1002A658, 0x100380B0, 0x10038600, 0x10039008,
 *       0x10039018, 0x10039028, 0x10039038, 0x10039048, 0x10039058,
 *       0x10039060, 0x10039070, 0x10039080, 0x10039088, 0x10039090
 *
 * What the code does
 * ------------------
 * It calls `sub_6A8AB0` and passes it its first argument. It then calls
 * `sub_6A8948` and passes it two arguments: its first argument and the
 * string `"CLuaObjectNode"`. It then calls `sub_6A8948` and passes it two
 * arguments: its first argument and the string `"CColor"`. It then calls
 * `sub_6A8948` and passes it two arguments: its first argument and the
 * string `"CLuaObjectMaterial"`. It then calls `sub_6A8338` and passes it
 * three arguments: its first argument; 0; and 0. It then calls
 * `sub_6A77C0` and passes it two arguments: its first argument and 0. It
 * then calls `sub_6A8130` and passes it five arguments: its first
 * argument; the string `"Material"`; the string `"CLuaObjectMaterial"`;
 * the string `"CLuaObjectNode"`; and the address of the function
 * `sub_74B054`. It then calls `sub_6A77C0` and passes it two arguments:
 * its first argument and the string `"Material"`. It then calls
 * `sub_6A7A40` and passes it four arguments: its first argument; the
 * string `"specularEnable"`; the address of the function `sub_74B0F4`;
 * and the address of the function `sub_74B180`. It then calls
 * `sub_6A7A40` and passes it four arguments: its first argument; the
 * string `"specularPower"`; the address of the function `sub_74B264`; and
 * the address of the function `sub_74B2EC`. It then calls `sub_6A7A40`
 * and passes it four arguments: its first argument; the string
 * `"emissivePower"`; the address of the function `sub_74B3C0`; and the
 * address of the function `sub_74B448`. It then calls `sub_6A7A40` and
 * passes it four arguments: its first argument; the string `"blendMode"`;
 * the address of the function `sub_74B51C`; and the address of the
 * function `sub_74B5DC`. It then calls `sub_6A7A40` and passes it four
 * arguments: its first argument; the string `"culling"`; the address of
 * the function `sub_74B6C0`; and the address of the function
 * `sub_74B780`. It then calls `sub_6A7A40` and passes it four arguments:
 * its first argument; the string `"fillMode"`; the address of the
 * function `sub_74B864`; and the address of the function `sub_74B924`. It
 * then calls `sub_6A7A40` and passes it four arguments: its first
 * argument; the string `"shadeType"`; the address of the function
 * `sub_74BA08`; and the address of the function `sub_74BAC8`. It then
 * calls `sub_6A7A40` and passes it four arguments: its first argument;
 * the string `"ambient"`; the address of the function `sub_74BBAC`; and
 * the address of the function `sub_74BC3C`. It then calls `sub_6A7A40`
 * and passes it four arguments: its first argument; the string
 * `"diffuse"`; the address of the function `sub_74BD18`; and the address
 * of the function `sub_74BDA8`. It then calls `sub_6A7A40` and passes it
 * four arguments: its first argument; the string `"specular"`; the
 * address of the function `sub_74BE84`; and the address of the function
 * `sub_74BF14`. It then calls `sub_6A7798` and passes it its first
 * argument. It then calls `sub_6A7798` and passes it its first argument.
 * It returns 1.
 *
 * The extent
 * ----------
 * A frame and 20 calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3D84(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads 35 entries there, through the pointer, from -0x8000 on; the other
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
 * * The name.  `sub_74BFF0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_74B054(void);
extern void sub_74B0F4(void);
extern void sub_74B180(void);
extern void sub_74B264(void);
extern void sub_74B2EC(void);
extern void sub_74B3C0(void);
extern void sub_74B448(void);
extern void sub_74B51C(void);
extern void sub_74B5DC(void);
extern void sub_74B6C0(void);
extern void sub_74B780(void);
extern void sub_74B864(void);
extern void sub_74B924(void);
extern void sub_74BA08(void);
extern void sub_74BAC8(void);
extern void sub_74BBAC(void);
extern void sub_74BC3C(void);
extern void sub_74BD18(void);
extern void sub_74BDA8(void);
extern void sub_74BE84(void);
extern void sub_74BF14(void);
extern void sub_6A7798(int);
extern void sub_6A77C0(int, char *);
extern void sub_6A7A40(int, char *, char *, char *);
extern void sub_6A8130(int, char *, char *, char *, char *);
extern void sub_6A8338(int, int, int);
extern void sub_6A8948(int, char *);
extern void sub_6A8AB0(int);

int sub_74BFF0(int p0)
{
    sub_6A8AB0(p0);
    sub_6A8948(p0, "CLuaObjectNode");
    sub_6A8948(p0, "CColor");
    sub_6A8948(p0, "CLuaObjectMaterial");
    sub_6A8338(p0, 0, 0);
    sub_6A77C0(p0, 0);
    sub_6A8130(p0,
               "Material",
               "CLuaObjectMaterial",
               "CLuaObjectNode",
               sub_74B054);
    sub_6A77C0(p0, "Material");
    sub_6A7A40(p0, "specularEnable", sub_74B0F4, sub_74B180);
    sub_6A7A40(p0, "specularPower", sub_74B264, sub_74B2EC);
    sub_6A7A40(p0, "emissivePower", sub_74B3C0, sub_74B448);
    sub_6A7A40(p0, "blendMode", sub_74B51C, sub_74B5DC);
    sub_6A7A40(p0, "culling", sub_74B6C0, sub_74B780);
    sub_6A7A40(p0, "fillMode", sub_74B864, sub_74B924);
    sub_6A7A40(p0, "shadeType", sub_74BA08, sub_74BAC8);
    sub_6A7A40(p0, "ambient", sub_74BBAC, sub_74BC3C);
    sub_6A7A40(p0, "diffuse", sub_74BD18, sub_74BDA8);
    sub_6A7A40(p0, "specular", sub_74BE84, sub_74BF14);
    sub_6A7798(p0);
    sub_6A7798(p0);
    return 1;
}
