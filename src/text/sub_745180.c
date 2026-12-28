/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with six tests: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00745180
 * Extent   : 0x00745180 .. 0x0074525C (220 bytes, 55 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_7343EC`, at 0x007343EC (disc)
 * Callee   : `sub_73443C`, at 0x0073443C (disc)
 * Callee   : `sub_734504`, at 0x00734504 (disc)
 * Callee   : `sub_73484C`, at 0x0073484C (disc)
 * Callee   : `sub_810478`, at 0x00810478 (disc)
 * Callee   : `sub_810580`, at 0x00810580 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC0B0 (disc), the TOC entry it reads
 * Strings  : 0x10038458 (disc), the file's string literals
 * File TOC : 0x008570E4 (disc), the file's own TOC (-mminimal-toc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 220 bytes at
 *            0x00745180 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC0B0, the linked strings are the
 *            disc's bytes at 0x10038458 and the linked file's TOC is the
 *            disc's bytes at 0x008570E4.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_745180.c
 *     disc: match: 220 bytes at 0x745180, and its TOC entries at 0x8AC0B0,
 *       and its strings at 0x10038458,
 *       and its file's TOC at 0x8570E4
 *
 * What the code does
 * ------------------
 * It calls `sub_73484C` and `sub_73443C`. It tests `r1 == 0`: when it
 * holds, it calls `sub_7343EC` and tests again. It calls `sub_73443C`. It
 * tests `r5 == 0`: when it holds, it calls `sub_7343EC` and tests again;
 * otherwise it moves its variable on. It calls `sub_810478`.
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
 * The function reads one entry of the TOC, with `lwz r30,-0x3DAC(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, a global's address on four
 * bytes and a float on eight, and in the TOC one entry for the file, the
 * address 0x8000 past their start (`.tc32`).  The code reads two entries
 * there, through the pointer, from -0x8000 on: they are the first of the
 * file's.  The link places the TOC entry at the slot and the file's TOC
 * at 0x8570E4, the `File TOC` line, and the gate compares the bytes of
 * both with the disc's: the pointer is the disc's, and an entry that
 * holds the address of a string is relocated to the literal of the
 * source, which the link places at the `Strings` line's address, and the
 * gate compares its bytes with the disc's there.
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
 *   minimal TOC).  The entries it reads are the first of the file's TOC,
 *   where a file that holds this function alone lays them; what the other
 *   functions of the game's file read is not reproduced here.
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_745180` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char *sub_7343EC(int);
extern char *sub_73443C(int);
extern char *sub_734504(int);
extern void sub_73484C(int, int, int);
extern void sub_810478(int);
extern void sub_810580(char *, char *, int);

void sub_745180(int p0, int p1, int p2)
{
    int x0;
    sub_73484C(p0, p1, p2);
    char *r1 = sub_73443C(p0);
    if (r1 == 0) {
        char *r2 = sub_7343EC(p0);
        if (r2 == 0) {
            char *r3 = sub_734504(p0);
            if (r3 == 0) {
                sub_810580("IsTable( ) || IsUserData( ) || IsNil( )",
                    "x:/rcf/code/devel/sdk/anark/Framework/AKLuaTable.cpp",
                    0x4F);
            }
        }
    }
    char *r5 = sub_73443C(p0);
    if (r5 == 0) {
        char *r6 = sub_7343EC(p0);
        if (r6 == 0) {
            char *r7 = sub_734504(p0);
            x0 = 0;
            if (r7 != 0) {
                x0 = 1;
            }
        } else {
            x0 = 1;
        }
    } else {
        x0 = 1;
    }
    sub_810478(x0);
}
