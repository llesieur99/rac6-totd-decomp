/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 38 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00752130
 * Extent   : 0x00752130 .. 0x0075249C (876 bytes, 219 instructions)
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
 * Slot     : 0x008AC0F4 (disc), the TOC entry it reads
 * Function : `sub_750938`, at 0x00750938 (disc), its descriptor at 0x008834C0
 * Function : `sub_7509A8`, at 0x007509A8 (disc), its descriptor at 0x008834C8
 * Function : `sub_750A80`, at 0x00750A80 (disc), its descriptor at 0x008834D0
 * Function : `sub_750B7C`, at 0x00750B7C (disc), its descriptor at 0x008834D8
 * Function : `sub_750CF8`, at 0x00750CF8 (disc), its descriptor at 0x008834E0
 * Function : `sub_750DF8`, at 0x00750DF8 (disc), its descriptor at 0x008834E8
 * Function : `sub_750EF8`, at 0x00750EF8 (disc), its descriptor at 0x008834F0
 * Function : `sub_750FF4`, at 0x00750FF4 (disc), its descriptor at 0x008834F8
 * Function : `sub_7515E4`, at 0x007515E4 (disc), its descriptor at 0x00883500
 * Function : `sub_75171C`, at 0x0075171C (disc), its descriptor at 0x00883508
 * Function : `sub_75181C`, at 0x0075181C (disc), its descriptor at 0x00883510
 * Function : `sub_751A0C`, at 0x00751A0C (disc), its descriptor at 0x00883518
 * Function : `sub_751BFC`, at 0x00751BFC (disc), its descriptor at 0x00883520
 * Function : `sub_751DEC`, at 0x00751DEC (disc), its descriptor at 0x00883528
 * Function : `sub_751EEC`, at 0x00751EEC (disc), its descriptor at 0x00883530
 * Function : `sub_752064`, at 0x00752064 (disc), its descriptor at 0x00883538
 * Function : `sub_75249C`, at 0x0075249C (disc), its descriptor at 0x00883548
 * Function : `sub_75251C`, at 0x0075251C (disc), its descriptor at 0x00883550
 * Function : `sub_7525E8`, at 0x007525E8 (disc), its descriptor at 0x00883558
 * Function : `sub_752668`, at 0x00752668 (disc), its descriptor at 0x00883560
 * Function : `sub_752734`, at 0x00752734 (disc), its descriptor at 0x00883568
 * Function : `sub_7527B4`, at 0x007527B4 (disc), its descriptor at 0x00883570
 * Function : `sub_752880`, at 0x00752880 (disc), its descriptor at 0x00883578
 * Function : `sub_752900`, at 0x00752900 (disc), its descriptor at 0x00883580
 * Function : `sub_7529CC`, at 0x007529CC (disc), its descriptor at 0x00883588
 * Function : `sub_752A4C`, at 0x00752A4C (disc), its descriptor at 0x00883590
 * Function : `sub_752B18`, at 0x00752B18 (disc), its descriptor at 0x00883598
 * Function : `sub_752B98`, at 0x00752B98 (disc), its descriptor at 0x008835A0
 * Function : `sub_752C64`, at 0x00752C64 (disc), its descriptor at 0x008835A8
 * Function : `sub_752CE4`, at 0x00752CE4 (disc), its descriptor at 0x008835B0
 * Function : `sub_752DB0`, at 0x00752DB0 (disc), its descriptor at 0x008835B8
 * Function : `sub_752E30`, at 0x00752E30 (disc), its descriptor at 0x008835C0
 * Function : `sub_752EFC`, at 0x00752EFC (disc), its descriptor at 0x008835C8
 * Function : `sub_752F7C`, at 0x00752F7C (disc), its descriptor at 0x008835D0
 * Function : `sub_753048`, at 0x00753048 (disc), its descriptor at 0x008835D8
 * Function : `sub_7530C8`, at 0x007530C8 (disc), its descriptor at 0x008835E0
 * Function : `sub_753194`, at 0x00753194 (disc), its descriptor at 0x008835E8
 * Function : `sub_753214`, at 0x00753214 (disc), its descriptor at 0x008835F0
 * Function : `sub_7532E0`, at 0x007532E0 (disc), its descriptor at 0x008835F8
 * Function : `sub_753360`, at 0x00753360 (disc), its descriptor at 0x00883600
 * Function : `sub_75342C`, at 0x0075342C (disc), its descriptor at 0x00883608
 * Function : `sub_7534AC`, at 0x007534AC (disc), its descriptor at 0x00883610
 * Function : `sub_753578`, at 0x00753578 (disc), its descriptor at 0x00883618
 * Function : `sub_7535F8`, at 0x007535F8 (disc), its descriptor at 0x00883620
 * Function : `sub_7536C4`, at 0x007536C4 (disc), its descriptor at 0x00883628
 * Function : `sub_753744`, at 0x00753744 (disc), its descriptor at 0x00883630
 * Function : `sub_753810`, at 0x00753810 (disc), its descriptor at 0x00883638
 * File TOC : 0x0085777C (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x00857784, 0x0085780C, 0x00857810, 0x00857814,
 *            0x00857818, 0x0085781C, 0x00857820, 0x00857824,
 *            0x00857828, 0x0085782C, 0x00857830, 0x00857834,
 *            0x00857838, 0x0085783C, 0x00857840, 0x00857844,
 *            0x00857848, 0x0085784C, 0x00857850, 0x00857854,
 *            0x00857858, 0x0085785C, 0x00857860, 0x00857864,
 *            0x00857868, 0x0085786C, 0x00857870, 0x00857874,
 *            0x00857878, 0x0085787C, 0x00857880, 0x00857884,
 *            0x00857888, 0x0085788C, 0x00857890, 0x00857894,
 *            0x00857898, 0x0085789C, 0x008578A0, 0x008578A4,
 *            0x008578A8, 0x008578AC, 0x008578B0, 0x008578B4,
 *            0x008578B8, 0x008578BC, 0x008578C0, 0x008578C4,
 *            0x008578C8, 0x008578CC, 0x008578D0, 0x008578D4,
 *            0x008578D8, 0x008578DC, 0x008578E0, 0x008578E4,
 *            0x008578E8, 0x008578EC, 0x008578F0, 0x008578F4,
 *            0x008578F8, 0x008578FC, 0x00857900, 0x00857904,
 *            0x00857908, 0x0085790C, 0x00857910, 0x00857914,
 *            0x00857918, 0x0085791C, 0x00857920, 0x00857924,
 *            0x00857928, 0x0085792C, 0x00857930, 0x00857934,
 *            0x00857938, 0x0085793C, 0x00857940 (disc),
 *            the 79 entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 876 bytes at
 *            0x00752130 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC0F4, the linked strings are the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_752130.c
 *     disc: match: 876 bytes at 0x752130, and its TOC entries at 0x8AC0F4,
 *       and its file's TOC entries at 0x857784, 0x85780C, 0x857810, 0x857814,
 *       0x857818, 0x85781C, 0x857820, 0x857824, 0x857828, 0x85782C, 0x857830,
 *       0x857834, 0x857838, 0x85783C, 0x857840, 0x857844, 0x857848, 0x85784C,
 *       0x857850, 0x857854, 0x857858, 0x85785C, 0x857860, 0x857864, 0x857868,
 *       0x85786C, 0x857870, 0x857874, 0x857878, 0x85787C, 0x857880, 0x857884,
 *       0x857888, 0x85788C, 0x857890, 0x857894, 0x857898, 0x85789C, 0x8578A0,
 *       0x8578A4, 0x8578A8, 0x8578AC, 0x8578B0, 0x8578B4, 0x8578B8, 0x8578BC,
 *       0x8578C0, 0x8578C4, 0x8578C8, 0x8578CC, 0x8578D0, 0x8578D4, 0x8578D8,
 *       0x8578DC, 0x8578E0, 0x8578E4, 0x8578E8, 0x8578EC, 0x8578F0, 0x8578F4,
 *       0x8578F8, 0x8578FC, 0x857900, 0x857904, 0x857908, 0x85790C, 0x857910,
 *       0x857914, 0x857918, 0x85791C, 0x857920, 0x857924, 0x857928, 0x85792C,
 *       0x857930, 0x857934, 0x857938, 0x85793C, 0x857940,
 *       and its strings at 0x10005B48, 0x10005B58, 0x10005B68, 0x10005B78,
 *       0x10012C10, 0x10020730, 0x10027458, 0x1002AEB0, 0x1002CE68,
 *       0x100385B0, 0x100398A8, 0x1003A020, 0x1003A030, 0x1003A040,
 *       0x1003A050, 0x1003A060, 0x1003A070, 0x1003A078, 0x1003A080,
 *       0x1003A088, 0x1003A090, 0x1003A098, 0x1003A0A0, 0x1003A0A8,
 *       0x1003A0B0, 0x1003A0B8, 0x1003A0C0, 0x1003A0C8, 0x1003A0D0,
 *       0x1003A0D8, 0x1003A558, 0x10040C88
 *
 * What the code does
 * ------------------
 * It calls `sub_6A8AB0` and passes it its first argument. It then calls
 * `sub_6A8948` and passes it two arguments: its first argument and the
 * string `"CMatrix"`. It then calls `sub_6A8338` and passes it three
 * arguments: its first argument; 0; and 0. It then calls `sub_6A77C0` and
 * passes it two arguments: its first argument and 0. It then calls
 * `sub_6A8130` and passes it five arguments: its first argument; the
 * string `"Matrix"`; the string `"CMatrix"`; the string `""`; and the
 * address of the function `sub_750938`. It then calls `sub_6A77C0` and
 * passes it two arguments: its first argument and the string `"Matrix"`.
 * It then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"new"`; and the address of the function
 * `sub_7509A8`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"isIdentity"`; and the address of the
 * function `sub_750A80`. It then calls `sub_6A7C30` and passes it three
 * arguments: its first argument; the string `"multiply"`; and the address
 * of the function `sub_750B7C`. It then calls `sub_6A7C30` and passes it
 * three arguments: its first argument; the string `"transpose"`; and the
 * address of the function `sub_750CF8`. It then calls `sub_6A7C30` and
 * passes it three arguments: its first argument; the string `"identity"`;
 * and the address of the function `sub_750DF8`. It then calls
 * `sub_6A7C30` and passes it three arguments: its first argument; the
 * string `"tostring"`; and the address of the function `sub_750EF8`. It
 * then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"set"`; and the address of the function
 * `sub_750FF4`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"set"`; and the address of the function
 * `sub_7515E4`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"copy"`; and the address of the
 * function `sub_75171C`. It then calls `sub_6A7C30` and passes it three
 * arguments: its first argument; the string `"scale"`; and the address of
 * the function `sub_75181C`. It then calls `sub_6A7C30` and passes it
 * three arguments: its first argument; the string `"translate"`; and the
 * address of the function `sub_751A0C`. It then calls `sub_6A7C30` and
 * passes it three arguments: its first argument; the string `"rotate"`;
 * and the address of the function `sub_751BFC`. It then calls
 * `sub_6A7C30` and passes it three arguments: its first argument; the
 * string `"invert"`; and the address of the function `sub_751DEC`. It
 * then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"equals"`; and the address of the function
 * `sub_751EEC`. It then calls `sub_6A7A40` and passes it four arguments:
 * its first argument; the string `"_11"`; the address of the function
 * `sub_75249C`; and the address of the function `sub_75251C`. It then
 * calls `sub_6A7A40` and passes it four arguments: its first argument;
 * the string `"_12"`; the address of the function `sub_7525E8`; and the
 * address of the function `sub_752668`. It then calls `sub_6A7A40` and
 * passes it four arguments: its first argument; the string `"_13"`; the
 * address of the function `sub_752734`; and the address of the function
 * `sub_7527B4`. It then calls `sub_6A7A40` and passes it four arguments:
 * its first argument; the string `"_14"`; the address of the function
 * `sub_752880`; and the address of the function `sub_752900`. It then
 * calls `sub_6A7A40` and passes it four arguments: its first argument;
 * the string `"_21"`; the address of the function `sub_7529CC`; and the
 * address of the function `sub_752A4C`. It then calls `sub_6A7A40` and
 * passes it four arguments: its first argument; the string `"_22"`; the
 * address of the function `sub_752B18`; and the address of the function
 * `sub_752B98`. It then calls `sub_6A7A40` and passes it four arguments:
 * its first argument; the string `"_23"`; the address of the function
 * `sub_752C64`; and the address of the function `sub_752CE4`. It then
 * calls `sub_6A7A40` and passes it four arguments: its first argument;
 * the string `"_24"`; the address of the function `sub_752DB0`; and the
 * address of the function `sub_752E30`. It then calls `sub_6A7A40` and
 * passes it four arguments: its first argument; the string `"_31"`; the
 * address of the function `sub_752EFC`; and the address of the function
 * `sub_752F7C`. It then calls `sub_6A7A40` and passes it four arguments:
 * its first argument; the string `"_32"`; the address of the function
 * `sub_753048`; and the address of the function `sub_7530C8`. It then
 * calls `sub_6A7A40` and passes it four arguments: its first argument;
 * the string `"_33"`; the address of the function `sub_753194`; and the
 * address of the function `sub_753214`. It then calls `sub_6A7A40` and
 * passes it four arguments: its first argument; the string `"_34"`; the
 * address of the function `sub_7532E0`; and the address of the function
 * `sub_753360`. It then calls `sub_6A7A40` and passes it four arguments:
 * its first argument; the string `"_41"`; the address of the function
 * `sub_75342C`; and the address of the function `sub_7534AC`. It then
 * calls `sub_6A7A40` and passes it four arguments: its first argument;
 * the string `"_42"`; the address of the function `sub_753578`; and the
 * address of the function `sub_7535F8`. It then calls `sub_6A7A40` and
 * passes it four arguments: its first argument; the string `"_43"`; the
 * address of the function `sub_7536C4`; and the address of the function
 * `sub_753744`. It then calls `sub_6A7A40` and passes it four arguments:
 * its first argument; the string `"_44"`; the address of the function
 * `sub_753810`; and the address of the function `sub_752064`. It then
 * calls `sub_6A7798` and passes it its first argument. It then calls
 * `sub_6A7798` and passes it its first argument. It returns 1.
 *
 * The extent
 * ----------
 * A frame and 38 calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3D68(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads 79 entries there, through the pointer, from -0x8000 on; the other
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
 * * The name.  `sub_752130` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_750938(void);
extern void sub_7509A8(void);
extern void sub_750A80(void);
extern void sub_750B7C(void);
extern void sub_750CF8(void);
extern void sub_750DF8(void);
extern void sub_750EF8(void);
extern void sub_750FF4(void);
extern void sub_7515E4(void);
extern void sub_75171C(void);
extern void sub_75181C(void);
extern void sub_751A0C(void);
extern void sub_751BFC(void);
extern void sub_751DEC(void);
extern void sub_751EEC(void);
extern void sub_752064(void);
extern void sub_75249C(void);
extern void sub_75251C(void);
extern void sub_7525E8(void);
extern void sub_752668(void);
extern void sub_752734(void);
extern void sub_7527B4(void);
extern void sub_752880(void);
extern void sub_752900(void);
extern void sub_7529CC(void);
extern void sub_752A4C(void);
extern void sub_752B18(void);
extern void sub_752B98(void);
extern void sub_752C64(void);
extern void sub_752CE4(void);
extern void sub_752DB0(void);
extern void sub_752E30(void);
extern void sub_752EFC(void);
extern void sub_752F7C(void);
extern void sub_753048(void);
extern void sub_7530C8(void);
extern void sub_753194(void);
extern void sub_753214(void);
extern void sub_7532E0(void);
extern void sub_753360(void);
extern void sub_75342C(void);
extern void sub_7534AC(void);
extern void sub_753578(void);
extern void sub_7535F8(void);
extern void sub_7536C4(void);
extern void sub_753744(void);
extern void sub_753810(void);
extern void sub_6A7798(int);
extern void sub_6A77C0(int, char *);
extern void sub_6A7A40(int, char *, char *, char *);
extern void sub_6A7C30(int, char *, char *);
extern void sub_6A8130(int, char *, char *, char *, char *);
extern void sub_6A8338(int, int, int);
extern void sub_6A8948(int, char *);
extern void sub_6A8AB0(int);

int sub_752130(int p0)
{
    sub_6A8AB0(p0);
    sub_6A8948(p0, "CMatrix");
    sub_6A8338(p0, 0, 0);
    sub_6A77C0(p0, 0);
    sub_6A8130(p0, "Matrix", "CMatrix", "", sub_750938);
    sub_6A77C0(p0, "Matrix");
    sub_6A7C30(p0, "new", sub_7509A8);
    sub_6A7C30(p0, "isIdentity", sub_750A80);
    sub_6A7C30(p0, "multiply", sub_750B7C);
    sub_6A7C30(p0, "transpose", sub_750CF8);
    sub_6A7C30(p0, "identity", sub_750DF8);
    sub_6A7C30(p0, "tostring", sub_750EF8);
    sub_6A7C30(p0, "set", sub_750FF4);
    sub_6A7C30(p0, "set", sub_7515E4);
    sub_6A7C30(p0, "copy", sub_75171C);
    sub_6A7C30(p0, "scale", sub_75181C);
    sub_6A7C30(p0, "translate", sub_751A0C);
    sub_6A7C30(p0, "rotate", sub_751BFC);
    sub_6A7C30(p0, "invert", sub_751DEC);
    sub_6A7C30(p0, "equals", sub_751EEC);
    sub_6A7A40(p0, "_11", sub_75249C, sub_75251C);
    sub_6A7A40(p0, "_12", sub_7525E8, sub_752668);
    sub_6A7A40(p0, "_13", sub_752734, sub_7527B4);
    sub_6A7A40(p0, "_14", sub_752880, sub_752900);
    sub_6A7A40(p0, "_21", sub_7529CC, sub_752A4C);
    sub_6A7A40(p0, "_22", sub_752B18, sub_752B98);
    sub_6A7A40(p0, "_23", sub_752C64, sub_752CE4);
    sub_6A7A40(p0, "_24", sub_752DB0, sub_752E30);
    sub_6A7A40(p0, "_31", sub_752EFC, sub_752F7C);
    sub_6A7A40(p0, "_32", sub_753048, sub_7530C8);
    sub_6A7A40(p0, "_33", sub_753194, sub_753214);
    sub_6A7A40(p0, "_34", sub_7532E0, sub_753360);
    sub_6A7A40(p0, "_41", sub_75342C, sub_7534AC);
    sub_6A7A40(p0, "_42", sub_753578, sub_7535F8);
    sub_6A7A40(p0, "_43", sub_7536C4, sub_753744);
    sub_6A7A40(p0, "_44", sub_753810, sub_752064);
    sub_6A7798(p0);
    sub_6A7798(p0);
    return 1;
}
