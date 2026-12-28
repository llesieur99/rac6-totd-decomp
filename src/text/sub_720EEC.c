/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls `sub_758828` and `sub_758860`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00720EEC
 * Extent   : 0x00720EEC .. 0x00721024 (312 bytes, 78 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_758828`, at 0x00758828 (disc)
 * Callee   : `sub_758860`, at 0x00758860 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC080 (disc), the TOC entry it reads
 * Global   : `g_10850270`, at 0x10850270 (disc)
 * Global   : `g_10850274`, at 0x10850274 (disc)
 * Global   : `g_10850278`, at 0x10850278 (disc)
 * Global   : `g_1085027C`, at 0x1085027C (disc)
 * Global   : `g_10850280`, at 0x10850280 (disc)
 * File TOC : 0x00856CF0 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x00856CF8, 0x00856D50, 0x00856D54, 0x00856D58,
 *            0x00856D5C, 0x00856D60, 0x00856D64, 0x00856D68,
 *            0x00856D6C, 0x00856D70 (disc),
 *            the ten entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 312 bytes at
 *            0x00720EEC are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC080, the linked strings are the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_720EEC.c
 *     disc: match: 312 bytes at 0x720EEC, and its TOC entries at 0x8AC080,
 *       and its file's TOC entries at 0x856CF8, 0x856D50, 0x856D54, 0x856D58,
 *       0x856D5C, 0x856D60, 0x856D64, 0x856D68, 0x856D6C, 0x856D70,
 *       and its strings at 0x10037B70, 0x10037B80, 0x10037B98, 0x10037BB8,
 *       0x10037BC8
 *
 * What the code does
 * ------------------
 * It tests `p1 == 0xFFFF && p0 == 1`: when it holds, it calls
 * `sub_758828` and `sub_758860` and writes five fields.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3DDC(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads ten entries there, through the pointer, from -0x8000 on; the
 * other functions of the game's file read the ones before.  The gate lays
 * each entry the compiler writes, in the compiler's assembly, at the slot
 * of the `File slots` line that holds its value on the disc, one slot
 * each, and the assembler computes the displacements.  The bytes of the
 * entries are compared too: the pointer is the disc's, and an entry that
 * holds the address of a global is relocated to the global, which the
 * link places at its disc address; an entry that holds the address of a
 * string is relocated to the literal of the source, which the link places
 * at the address the disc's entry holds, and the gate compares its bytes
 * with the disc's there.
 *
 * The frame
 * ---------
 * The locals `l0`, `l1`, `l2`, `l3` and `l4` are in the frame of 176
 * bytes, above the 112 bytes it starts with - the link area and the
 * parameter area of the calls it makes - and below the registers it
 * saves; the size of the frame is the compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_758860`.  The code hands it one, more than the
 *   none its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r3` before the call, and
 *   the compiler keeps no value nothing uses.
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
 * * The globals.  Their types are not known: each is reached as bytes,
 *   and no structure is invented for any.  `g_` and the address on the
 *   disc make their aliases.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_720EEC` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char g_10850270[];
extern char g_10850274[];
extern char g_10850278[];
extern char g_1085027C[];
extern char g_10850280[];
extern void sub_758828(char *, char *);
extern void sub_758860(char *);

void sub_720EEC(int p0, int p1)
{
    unsigned int l0;
    unsigned int l1;
    unsigned int l2;
    unsigned int l3;
    unsigned int l4;
    if (p1 == 0xFFFF && p0 == 1) {
        sub_758828(&l4, "__luacontext");
        *(unsigned int *)g_10850280 = l4;
        sub_758860(&l4);
        sub_758828(&l3, "__luainitialized");
        *(unsigned int *)g_1085027C = l3;
        sub_758860(&l3);
        sub_758828(&l2, "__luafunctionsinitialized");
        *(unsigned int *)g_10850278 = l2;
        sub_758860(&l2);
        sub_758828(&l1, "_AKPrebuffer");
        *(unsigned int *)g_10850274 = l1;
        sub_758860(&l1);
        sub_758828(&l0, "LuaContext");
        *(unsigned int *)g_10850270 = l0;
        sub_758860(&l0);
    }
}
