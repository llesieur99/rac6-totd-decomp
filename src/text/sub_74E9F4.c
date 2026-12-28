/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 42 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0074E9F4
 * Extent   : 0x0074E9F4 .. 0x0074ED98 (932 bytes, 233 instructions)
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
 * Slot     : 0x008AC0E0 (disc), the TOC entry it reads
 * Function : `sub_74C368`, at 0x0074C368 (disc), its descriptor at 0x00883290
 * Function : `sub_74C408`, at 0x0074C408 (disc), its descriptor at 0x00883298
 * Function : `sub_74C538`, at 0x0074C538 (disc), its descriptor at 0x008832A0
 * Function : `sub_74C684`, at 0x0074C684 (disc), its descriptor at 0x008832A8
 * Function : `sub_74C7E8`, at 0x0074C7E8 (disc), its descriptor at 0x008832B0
 * Function : `sub_74C970`, at 0x0074C970 (disc), its descriptor at 0x008832B8
 * Function : `sub_74CAD4`, at 0x0074CAD4 (disc), its descriptor at 0x008832C0
 * Function : `sub_74CBD4`, at 0x0074CBD4 (disc), its descriptor at 0x008832C8
 * Function : `sub_74CD9C`, at 0x0074CD9C (disc), its descriptor at 0x008832D0
 * Function : `sub_74CF64`, at 0x0074CF64 (disc), its descriptor at 0x008832D8
 * Function : `sub_74D0C0`, at 0x0074D0C0 (disc), its descriptor at 0x008832E0
 * Function : `sub_74D21C`, at 0x0074D21C (disc), its descriptor at 0x008832E8
 * Function : `sub_74D3E4`, at 0x0074D3E4 (disc), its descriptor at 0x008832F0
 * Function : `sub_74D578`, at 0x0074D578 (disc), its descriptor at 0x008832F8
 * Function : `sub_74D740`, at 0x0074D740 (disc), its descriptor at 0x00883300
 * Function : `sub_74D8D4`, at 0x0074D8D4 (disc), its descriptor at 0x00883308
 * Function : `sub_74DA9C`, at 0x0074DA9C (disc), its descriptor at 0x00883310
 * Function : `sub_74DC64`, at 0x0074DC64 (disc), its descriptor at 0x00883318
 * Function : `sub_74DCF0`, at 0x0074DCF0 (disc), its descriptor at 0x00883320
 * Function : `sub_74DDD4`, at 0x0074DDD4 (disc), its descriptor at 0x00883328
 * Function : `sub_74DE60`, at 0x0074DE60 (disc), its descriptor at 0x00883330
 * Function : `sub_74DEE8`, at 0x0074DEE8 (disc), its descriptor at 0x00883338
 * Function : `sub_74DFBC`, at 0x0074DFBC (disc), its descriptor at 0x00883340
 * Function : `sub_74E04C`, at 0x0074E04C (disc), its descriptor at 0x00883348
 * Function : `sub_74E128`, at 0x0074E128 (disc), its descriptor at 0x00883350
 * Function : `sub_74E1B8`, at 0x0074E1B8 (disc), its descriptor at 0x00883358
 * Function : `sub_74E294`, at 0x0074E294 (disc), its descriptor at 0x00883360
 * Function : `sub_74E324`, at 0x0074E324 (disc), its descriptor at 0x00883368
 * Function : `sub_74E400`, at 0x0074E400 (disc), its descriptor at 0x00883370
 * Function : `sub_74E490`, at 0x0074E490 (disc), its descriptor at 0x00883378
 * Function : `sub_74E56C`, at 0x0074E56C (disc), its descriptor at 0x00883380
 * Function : `sub_74E5FC`, at 0x0074E5FC (disc), its descriptor at 0x00883388
 * Function : `sub_74E6D8`, at 0x0074E6D8 (disc), its descriptor at 0x00883390
 * Function : `sub_74E768`, at 0x0074E768 (disc), its descriptor at 0x00883398
 * Function : `sub_74E844`, at 0x0074E844 (disc), its descriptor at 0x008833A0
 * Function : `sub_74E8D4`, at 0x0074E8D4 (disc), its descriptor at 0x008833A8
 * Function : `sub_74E964`, at 0x0074E964 (disc), its descriptor at 0x008833B0
 * File TOC : 0x00857434 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x0085743C, 0x00857478, 0x00857480, 0x0085749C,
 *            0x008574E8, 0x00857500, 0x0085750C, 0x00857510,
 *            0x00857514, 0x00857518, 0x0085751C, 0x00857520,
 *            0x00857524, 0x00857528, 0x0085752C, 0x00857530,
 *            0x00857534, 0x00857538, 0x0085753C, 0x00857540,
 *            0x00857544, 0x00857548, 0x0085754C, 0x00857550,
 *            0x00857554, 0x00857558, 0x0085755C, 0x00857560,
 *            0x00857564, 0x00857568, 0x0085756C, 0x00857570,
 *            0x00857574, 0x00857578, 0x0085757C, 0x00857580,
 *            0x00857584, 0x00857588, 0x0085758C, 0x00857590,
 *            0x00857594, 0x00857598, 0x0085759C, 0x008575A0,
 *            0x008575A4, 0x008575A8, 0x008575AC, 0x008575B0,
 *            0x008575B4, 0x008575B8, 0x008575BC, 0x008575C0,
 *            0x008575C4, 0x008575C8, 0x008575CC, 0x008575D0,
 *            0x008575D4, 0x008575D8, 0x008575DC, 0x008575E0,
 *            0x008575E4, 0x008575E8, 0x008575EC, 0x008575F0,
 *            0x008575F4, 0x008575F8, 0x008575FC, 0x00857600,
 *            0x00857604, 0x00857608, 0x0085760C (disc),
 *            the 71 entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 932 bytes at
 *            0x0074E9F4 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC0E0, the linked strings are the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_74E9F4.c
 *     disc: match: 932 bytes at 0x74E9F4, and its TOC entries at 0x8AC0E0,
 *       and its file's TOC entries at 0x85743C, 0x857478, 0x857480, 0x85749C,
 *       0x8574E8, 0x857500, 0x85750C, 0x857510, 0x857514, 0x857518, 0x85751C,
 *       0x857520, 0x857524, 0x857528, 0x85752C, 0x857530, 0x857534, 0x857538,
 *       0x85753C, 0x857540, 0x857544, 0x857548, 0x85754C, 0x857550, 0x857554,
 *       0x857558, 0x85755C, 0x857560, 0x857564, 0x857568, 0x85756C, 0x857570,
 *       0x857574, 0x857578, 0x85757C, 0x857580, 0x857584, 0x857588, 0x85758C,
 *       0x857590, 0x857594, 0x857598, 0x85759C, 0x8575A0, 0x8575A4, 0x8575A8,
 *       0x8575AC, 0x8575B0, 0x8575B4, 0x8575B8, 0x8575BC, 0x8575C0, 0x8575C4,
 *       0x8575C8, 0x8575CC, 0x8575D0, 0x8575D4, 0x8575D8, 0x8575DC, 0x8575E0,
 *       0x8575E4, 0x8575E8, 0x8575EC, 0x8575F0, 0x8575F4, 0x8575F8, 0x8575FC,
 *       0x857600, 0x857604, 0x857608, 0x85760C,
 *       and its strings at 0x1001C188, 0x1001F848, 0x10020730, 0x1002A658,
 *       0x10037F50, 0x10038840, 0x100388F8, 0x100389C8, 0x10039370,
 *       0x100393A8, 0x100393E0, 0x10039788, 0x100398A8, 0x10039918,
 *       0x10039928, 0x10039938, 0x10039950, 0x10039968, 0x10039980,
 *       0x10039990, 0x100399A0, 0x100399B0, 0x100399C0, 0x100399D8,
 *       0x100399F0, 0x10039A08, 0x10039A20, 0x10039A30, 0x10039A38,
 *       0x10039A48, 0x10039A50, 0x10039A68, 0x10039A80, 0x10039A98
 *
 * What the code does
 * ------------------
 * It calls `sub_6A8AB0` and passes it its first argument. It then calls
 * `sub_6A8948` and passes it two arguments: its first argument and the
 * string `"CLuaObjectNode"`. It then calls `sub_6A8948` and passes it two
 * arguments: its first argument and the string `"CRotation"`. It then
 * calls `sub_6A8948` and passes it two arguments: its first argument and
 * the string `"CMatrix"`. It then calls `sub_6A8948` and passes it two
 * arguments: its first argument and the string `"CLuaObjectEvent"`. It
 * then calls `sub_6A8948` and passes it two arguments: its first argument
 * and the string `"CLuaObjectElement"`. It then calls `sub_6A8948` and
 * passes it two arguments: its first argument and the string
 * `"CLuaTimeContext"`. It then calls `sub_6A8948` and passes it two
 * arguments: its first argument and the string `"CVector3"`. It then
 * calls `sub_6A8338` and passes it three arguments: its first argument;
 * 0; and 0. It then calls `sub_6A77C0` and passes it two arguments: its
 * first argument and 0. It then calls `sub_6A8130` and passes it five
 * arguments: its first argument; the string `"Node"`; the string
 * `"CLuaObjectNode"`; the string `"CLuaObjectElement"`; and the address
 * of the function `sub_74C368`. It then calls `sub_6A77C0` and passes it
 * two arguments: its first argument and the string `"Node"`. It then
 * calls `sub_6A7C30` and passes it three arguments: its first argument;
 * the string `"getNumChildren"`; and the address of the function
 * `sub_74C408`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"getChildByIndex"`; and the address of
 * the function `sub_74C538`. It then calls `sub_6A7C30` and passes it
 * three arguments: its first argument; the string `"getChildWithValue"`;
 * and the address of the function `sub_74C684`. It then calls
 * `sub_6A7C30` and passes it three arguments: its first argument; the
 * string `"getChildrenWithValue"`; and the address of the function
 * `sub_74C7E8`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"getChildValuesFor"`; and the address
 * of the function `sub_74C970`. It then calls `sub_6A7C30` and passes it
 * three arguments: its first argument; the string `"getTimeContext"`; and
 * the address of the function `sub_74CAD4`. It then calls `sub_6A7C30`
 * and passes it three arguments: its first argument; the string
 * `"calcBBox"`; and the address of the function `sub_74CBD4`. It then
 * calls `sub_6A7C30` and passes it three arguments: its first argument;
 * the string `"calcBBoxSelf"`; and the address of the function
 * `sub_74CD9C`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"fireEvent"`; and the address of the
 * function `sub_74CF64`. It then calls `sub_6A7C30` and passes it three
 * arguments: its first argument; the string `"processEvent"`; and the
 * address of the function `sub_74D0C0`. It then calls `sub_6A7C30` and
 * passes it three arguments: its first argument; the string
 * `"registerForEvent"`; and the address of the function `sub_74D21C`. It
 * then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"registerForEvent"`; and the address of the
 * function `sub_74D3E4`. It then calls `sub_6A7C30` and passes it three
 * arguments: its first argument; the string `"unregisterForEvent"`; and
 * the address of the function `sub_74D578`. It then calls `sub_6A7C30`
 * and passes it three arguments: its first argument; the string
 * `"unregisterForEvent"`; and the address of the function `sub_74D740`.
 * It then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"registerForChange"`; and the address of the
 * function `sub_74D8D4`. It then calls `sub_6A7C30` and passes it three
 * arguments: its first argument; the string `"unregisterForChange"`; and
 * the address of the function `sub_74DA9C`. It then calls `sub_6A7A40`
 * and passes it four arguments: its first argument; the string
 * `"active"`; the address of the function `sub_74DC64`; and the address
 * of the function `sub_74DCF0`. It then calls `sub_6A7A40` and passes it
 * four arguments: its first argument; the string `"globalactive"`; the
 * address of the function `sub_74DDD4`; and 0. It then calls `sub_6A7A40`
 * and passes it four arguments: its first argument; the string
 * `"opacity"`; the address of the function `sub_74DE60`; and the address
 * of the function `sub_74DEE8`. It then calls `sub_6A7A40` and passes it
 * four arguments: its first argument; the string `"position"`; the
 * address of the function `sub_74DFBC`; and the address of the function
 * `sub_74E04C`. It then calls `sub_6A7A40` and passes it four arguments:
 * its first argument; the string `"rotation"`; the address of the
 * function `sub_74E128`; and the address of the function `sub_74E1B8`. It
 * then calls `sub_6A7A40` and passes it four arguments: its first
 * argument; the string `"scale"`; the address of the function
 * `sub_74E294`; and the address of the function `sub_74E324`. It then
 * calls `sub_6A7A40` and passes it four arguments: its first argument;
 * the string `"pivot"`; the address of the function `sub_74E400`; and the
 * address of the function `sub_74E490`. It then calls `sub_6A7A40` and
 * passes it four arguments: its first argument; the string
 * `"positionVelocity"`; the address of the function `sub_74E56C`; and the
 * address of the function `sub_74E5FC`. It then calls `sub_6A7A40` and
 * passes it four arguments: its first argument; the string
 * `"rotationVelocity"`; the address of the function `sub_74E6D8`; and the
 * address of the function `sub_74E768`. It then calls `sub_6A7A40` and
 * passes it four arguments: its first argument; the string
 * `"lastGlobalTransform"`; the address of the function `sub_74E844`; and
 * 0. It then calls `sub_6A7A40` and passes it four arguments: its first
 * argument; the string `"localTransform"`; the address of the function
 * `sub_74E8D4`; and 0. It then calls `sub_6A7A40` and passes it four
 * arguments: its first argument; the string `"parent"`; the address of
 * the function `sub_74E964`; and 0. It then calls `sub_6A7798` and passes
 * it its first argument. It then calls `sub_6A7798` and passes it its
 * first argument. It returns 1.
 *
 * The extent
 * ----------
 * A frame and 42 calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3D7C(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads 71 entries there, through the pointer, from -0x8000 on; the other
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
 * * The name.  `sub_74E9F4` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_74C368(void);
extern void sub_74C408(void);
extern void sub_74C538(void);
extern void sub_74C684(void);
extern void sub_74C7E8(void);
extern void sub_74C970(void);
extern void sub_74CAD4(void);
extern void sub_74CBD4(void);
extern void sub_74CD9C(void);
extern void sub_74CF64(void);
extern void sub_74D0C0(void);
extern void sub_74D21C(void);
extern void sub_74D3E4(void);
extern void sub_74D578(void);
extern void sub_74D740(void);
extern void sub_74D8D4(void);
extern void sub_74DA9C(void);
extern void sub_74DC64(void);
extern void sub_74DCF0(void);
extern void sub_74DDD4(void);
extern void sub_74DE60(void);
extern void sub_74DEE8(void);
extern void sub_74DFBC(void);
extern void sub_74E04C(void);
extern void sub_74E128(void);
extern void sub_74E1B8(void);
extern void sub_74E294(void);
extern void sub_74E324(void);
extern void sub_74E400(void);
extern void sub_74E490(void);
extern void sub_74E56C(void);
extern void sub_74E5FC(void);
extern void sub_74E6D8(void);
extern void sub_74E768(void);
extern void sub_74E844(void);
extern void sub_74E8D4(void);
extern void sub_74E964(void);
extern void sub_6A7798(int);
extern void sub_6A77C0(int, char *);
extern void sub_6A7A40(int, char *, char *, char *);
extern void sub_6A7C30(int, char *, char *);
extern void sub_6A8130(int, char *, char *, char *, char *);
extern void sub_6A8338(int, int, int);
extern void sub_6A8948(int, char *);
extern void sub_6A8AB0(int);

int sub_74E9F4(int p0)
{
    sub_6A8AB0(p0);
    sub_6A8948(p0, "CLuaObjectNode");
    sub_6A8948(p0, "CRotation");
    sub_6A8948(p0, "CMatrix");
    sub_6A8948(p0, "CLuaObjectEvent");
    sub_6A8948(p0, "CLuaObjectElement");
    sub_6A8948(p0, "CLuaTimeContext");
    sub_6A8948(p0, "CVector3");
    sub_6A8338(p0, 0, 0);
    sub_6A77C0(p0, 0);
    sub_6A8130(p0, "Node", "CLuaObjectNode", "CLuaObjectElement", sub_74C368);
    sub_6A77C0(p0, "Node");
    sub_6A7C30(p0, "getNumChildren", sub_74C408);
    sub_6A7C30(p0, "getChildByIndex", sub_74C538);
    sub_6A7C30(p0, "getChildWithValue", sub_74C684);
    sub_6A7C30(p0, "getChildrenWithValue", sub_74C7E8);
    sub_6A7C30(p0, "getChildValuesFor", sub_74C970);
    sub_6A7C30(p0, "getTimeContext", sub_74CAD4);
    sub_6A7C30(p0, "calcBBox", sub_74CBD4);
    sub_6A7C30(p0, "calcBBoxSelf", sub_74CD9C);
    sub_6A7C30(p0, "fireEvent", sub_74CF64);
    sub_6A7C30(p0, "processEvent", sub_74D0C0);
    sub_6A7C30(p0, "registerForEvent", sub_74D21C);
    sub_6A7C30(p0, "registerForEvent", sub_74D3E4);
    sub_6A7C30(p0, "unregisterForEvent", sub_74D578);
    sub_6A7C30(p0, "unregisterForEvent", sub_74D740);
    sub_6A7C30(p0, "registerForChange", sub_74D8D4);
    sub_6A7C30(p0, "unregisterForChange", sub_74DA9C);
    sub_6A7A40(p0, "active", sub_74DC64, sub_74DCF0);
    sub_6A7A40(p0, "globalactive", sub_74DDD4, 0);
    sub_6A7A40(p0, "opacity", sub_74DE60, sub_74DEE8);
    sub_6A7A40(p0, "position", sub_74DFBC, sub_74E04C);
    sub_6A7A40(p0, "rotation", sub_74E128, sub_74E1B8);
    sub_6A7A40(p0, "scale", sub_74E294, sub_74E324);
    sub_6A7A40(p0, "pivot", sub_74E400, sub_74E490);
    sub_6A7A40(p0, "positionVelocity", sub_74E56C, sub_74E5FC);
    sub_6A7A40(p0, "rotationVelocity", sub_74E6D8, sub_74E768);
    sub_6A7A40(p0, "lastGlobalTransform", sub_74E844, 0);
    sub_6A7A40(p0, "localTransform", sub_74E8D4, 0);
    sub_6A7A40(p0, "parent", sub_74E964, 0);
    sub_6A7798(p0);
    sub_6A7798(p0);
    return 1;
}
