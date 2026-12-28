/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00742004
 * Extent   : 0x00742004 .. 0x00742154 (336 bytes, 84 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_734B04`, at 0x00734B04 (disc)
 * Callee   : `sub_783208`, at 0x00783208 (disc)
 * Callee   : `sub_7845F0`, at 0x007845F0 (disc)
 * Callee   : `sub_785D78`, at 0x00785D78 (disc)
 * Callee   : `sub_810478`, at 0x00810478 (disc)
 * Callee   : `sub_810580`, at 0x00810580 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC0A8 (disc), the TOC entry it reads
 * Global   : `g_1013712C`, at 0x1013712C (disc)
 * File TOC : 0x00857024 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x00857030, 0x00857038, 0x0085703C (disc),
 *            the three entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 336 bytes at
 *            0x00742004 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC0A8, the linked strings are the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_742004.c
 *     disc: match: 336 bytes at 0x742004, and its TOC entries at 0x8AC0A8,
 *       and its file's TOC entries at 0x857030, 0x857038, 0x85703C,
 *       and its strings at 0x100380C8, 0x10038278
 *
 * What the code does
 * ------------------
 * It tests `p2 == 0`: when it holds, it calls `sub_810580`. It calls
 * `sub_810478` and `sub_734B04` and `sub_7845F0`. It tests `r3 != 0`:
 * when it holds, it calls `sub_785D78`, writes four fields and tests
 * again.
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
 * The function reads one entry of the TOC, with `lwz r30,-0x3DB4(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads three entries there, through the pointer, from -0x8000 on; the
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
 * The locals `l0` and `l1` are in the frame of 176 bytes, above the 112
 * bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_783208`.  The code hands it four, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_785D78`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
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
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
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
 * * The name.  `sub_742004` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char g_1013712C[];
extern char *sub_734B04(int);
extern void sub_783208(char *, char *, unsigned int, int);
extern char *sub_7845F0(char *, char *, char *, int, int, char *);
extern void sub_785D78(char *, char *, int);
extern void sub_810478(int);
extern void sub_810580(char *, char *, int);

void sub_742004(int p0, int p1, char *p2)
{
    unsigned int l0;
    char *l1;
    if (p2 == 0) {
        sub_810580("inColor",
                   "x:/rcf/code/devel/sdk/anark/Framework/AKLuaObjectText.cpp",
                   0x75);
    }
    sub_810478((int)p2);
    char *r2 = sub_734B04(p0);
    l1 = 0;
    char *r3 = sub_7845F0(r2, p1, &l1, 0, 1, &l0);
    if (r3 != 0) {
        if (*(const unsigned int *)(r2 + 0x4) != l0) {
            sub_783208(r2, p1, l1, 4);
            sub_7845F0(r2, p1, &l1, 0, 1, g_1013712C);
        }
        char *v0 = l1;
        *(unsigned char *)v0 = *(const unsigned char *)p2;
        char *v1 = l1;
        *(unsigned char *)(v1 + 0x1) = *(const unsigned char *)(p2 + 0x1);
        char *v2 = l1;
        *(unsigned char *)(v2 + 0x2) = *(const unsigned char *)(p2 + 0x2);
        char *v3 = l1;
        *(unsigned char *)(v3 + 0x3) = *(const unsigned char *)(p2 + 0x3);
        sub_785D78(r2, p1, -1);
    }
}
