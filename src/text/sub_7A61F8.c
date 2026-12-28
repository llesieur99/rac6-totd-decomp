/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007A61F8
 * Extent   : 0x007A61F8 .. 0x007A6308 (272 bytes, 68 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_720A7C`, at 0x00720A7C (disc)
 * Callee   : `sub_743180`, at 0x00743180 (disc)
 * Callee   : `sub_74354C`, at 0x0074354C (disc)
 * Callee   : `sub_76F208`, at 0x0076F208 (disc)
 * Callee   : `sub_810478`, at 0x00810478 (disc)
 * Callee   : `sub_810580`, at 0x00810580 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC1A4 (disc), the TOC entry it reads
 * File TOC : 0x00859284 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x00859284, 0x00859288, 0x0085928C, 0x00859298 (disc),
 *            the four entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 272 bytes at
 *            0x007A61F8 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC1A4, the linked strings are the
 *            disc's bytes at the addresses the entries hold and the
 *            linked entries of the file's TOC hold what the disc's hold
 *            at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7A61F8.c
 *     disc: match: 272 bytes at 0x7A61F8, and its TOC entries at 0x8AC1A4,
 *       and its file's TOC entries at 0x859284, 0x859288, 0x85928C, 0x859298,
 *       and its strings at 0x10037CD0, 0x1003D6E0, 0x1003D778, 0x1003D7B0
 *
 * What the code does
 * ------------------
 * It calls `sub_74354C`. It tests `r0 == 0`: when it holds, it calls
 * `sub_810580`. It calls `sub_810478` and `sub_743180`. It tests
 * `r3 == 0`: when it holds, it calls `sub_810580`. It calls `sub_810478`
 * and `sub_76F208`. It tests `v0 == -1`: when it holds, it calls
 * `sub_810580`. It calls `sub_810478` and `sub_720A7C`.
 *
 * The extent
 * ----------
 * A frame and six calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3CB8(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads four entries there, through the pointer, from -0x8000 on; the
 * other functions of the game's file read the ones before.  The gate lays
 * each entry the compiler writes, in the compiler's assembly, at the slot
 * of the `File slots` line that holds its value on the disc, one slot
 * each, and the assembler computes the displacements.  The bytes of the
 * entries are compared too: the pointer is the disc's, and an entry that
 * holds the address of a string is relocated to the literal of the
 * source, which the link places at the address the disc's entry holds,
 * and the gate compares its bytes with the disc's there.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 160 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_810478`.  The code hands it one, more than the
 *   none its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r3` before the call, and
 *   the compiler keeps no value nothing uses.
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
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
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_7A61F8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_720A7C(char *, unsigned int *);
extern char *sub_743180(char *);
extern char *sub_74354C(int);
extern char *sub_76F208(int);
extern void sub_810478(int);
extern void sub_810580(char *, char *, int);

void sub_7A61F8(int p0, int p1)
{
    unsigned int l0;
    char *r0 = sub_74354C(p1);
    if (r0 == 0) {
        sub_810580("theLuaState",
                   "x:/rcf/code/devel/sdk/anark/Framework/AKLuaBindings.cpp",
                   0xEE);
    }
    sub_810478((int)r0);
    char *r3 = sub_743180(r0);
    if (r3 == 0) {
        sub_810580("theLuaContext",
                   "x:/rcf/code/devel/sdk/anark/Framework/AKLuaBindings.cpp",
                   0xF2);
    }
    sub_810478((int)r3);
    char *r6 = sub_76F208(p0);
    unsigned int v0 = *(const unsigned int *)r6;
    l0 = v0;
    if (v0 == -1) {
        sub_810580("theSceneElementID != ID_NONE",
                   "x:/rcf/code/devel/sdk/anark/Framework/AKLuaBindings.cpp",
                   0xF6);
    }
    unsigned int v1 = l0;
    sub_810478((int)((~v1) != 0));
    sub_720A7C(r3, &l0);
}
